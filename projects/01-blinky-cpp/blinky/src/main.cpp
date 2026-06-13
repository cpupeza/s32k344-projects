/*
 * Blinky — FRDM-A-S32K344 RGB LED
 *
 * Cycles the on-board RGB LED (D16) through Red → Green → Blue using bare
 * metal register access via the S32K344.h CMSIS device header.
 *
 * Hardware (UM12406, Table 1):
 *   Red   = PTA29  SIUL2 MSCR[29]  Active High
 *   Green = PTA30  SIUL2 MSCR[30]  Active High
 *   Blue  = PTA31  SIUL2 MSCR[31]  Active High
 *
 * Registers used:
 *   MC_ME.PRTN1_COFB0_CLKEN — peripheral clock gate (REQ13 = SIUL2)
 *   MC_ME.PRTN1_PUPD        — trigger clock update
 *   MC_ME.CTL_KEY           — unlock key sequence (0x5AF0 / 0xA50F)
 *   SIUL2.MSCR[n].R         — pin mux + direction (OBE=bit21, DSE=bit8)
 *   SIUL2.GPDOxx.B.PDO_N    — GPIO output data (1 = high)
 */

#include "S32K344.h"
#include <cstdint>

/* MSCR value for GPIO output:
 *   OBE  = bit 21 — output buffer enable
 *   DSE  = bit  8 — full drive strength
 *   SSS  = 0      — GPIO function (no alternate mux)
 */
static constexpr uint32_t MSCR_GPIO_OUTPUT = (1UL << 21U) | (1UL << 8U);

/* Blink half-period in NOP loops (~160 MHz core, rough timing) */
static constexpr uint32_t DELAY_TICKS = 3000000UL;

static void delay(volatile uint32_t ticks)
{
    while (ticks--) { __asm volatile("nop"); }
}

static void enableSiul2Clock()
{
    /* Enable SIUL2 clock via MC_ME Partition 1 COFB Set 0, REQ13.
     * Procedure: set REQ bit → set PCUD → write unlock keys → poll STAT.
     * SIUL2 is usually on by default after POR but we enable explicitly
     * to demonstrate the correct MC_ME clock gate pattern. */
    MC_ME.PRTN1_COFB0_CLKEN.B.REQ13 = 1U;
    MC_ME.PRTN1_PUPD.R               = 1U;   /* PCUD = 1: apply the update */
    MC_ME.CTL_KEY.R = 0x5AF0U;               /* first unlock key */
    MC_ME.CTL_KEY.R = 0xA50FU;               /* second unlock key */

    /* Wait until the clock is reported active in the status register */
    while ((MC_ME.PRTN1_COFB0_STAT.R & (1UL << 13U)) == 0U) {}
}

static void configureLedPins()
{
    /* Set PTA29, PTA30, PTA31 as GPIO outputs, full drive strength */
    SIUL2.MSCR[29U].R = MSCR_GPIO_OUTPUT;
    SIUL2.MSCR[30U].R = MSCR_GPIO_OUTPUT;
    SIUL2.MSCR[31U].R = MSCR_GPIO_OUTPUT;

    /* Start with all LEDs off */
    SIUL2.GPDO29.B.PDO_N = 0U;
    SIUL2.GPDO30.B.PDO_N = 0U;
    SIUL2.GPDO31.B.PDO_N = 0U;
}

int main()
{
    enableSiul2Clock();
    configureLedPins();

    for (;;)
    {
        /* Red */
        SIUL2.GPDO29.B.PDO_N = 1U;
        delay(DELAY_TICKS);
        SIUL2.GPDO29.B.PDO_N = 0U;

        /* Green */
        SIUL2.GPDO30.B.PDO_N = 1U;
        delay(DELAY_TICKS);
        SIUL2.GPDO30.B.PDO_N = 0U;

        /* Blue */
        SIUL2.GPDO31.B.PDO_N = 1U;
        delay(DELAY_TICKS);
        SIUL2.GPDO31.B.PDO_N = 0U;
    }
}
