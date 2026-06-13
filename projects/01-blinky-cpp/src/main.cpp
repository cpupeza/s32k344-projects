#include <cstdint>

/*
 * S32K344 GPIO blinky — bare-metal, no SDK.
 *
 * Target: on-board LED on PTD15 (FRDM-A-S32K344 / MINI-EVB).
 * Adjust PORT/PIN constants if your board routes the LED differently.
 *
 * Peripheral base addresses — S32K344 Reference Manual, Chapter "Memory Map".
 */

// System Integration Unit — controls peripheral clock gates
static volatile std::uint32_t* const MC_ME_PRTN1_COFB1_CLKEN =
    reinterpret_cast<volatile std::uint32_t*>(0x402DC1ACU); // SIUL2 clock enable

// SIUL2 — pin mux + GPIO control
static constexpr std::uint32_t SIUL2_BASE = 0x40290000U;

static volatile std::uint32_t* mscr(unsigned pin) {
    // MSCR registers: SIUL2_BASE + 0x240 + pin*4
    return reinterpret_cast<volatile std::uint32_t*>(SIUL2_BASE + 0x240U + pin * 4U);
}

// GPIO output data register (PGPDO) — one bit per pin, port D starts at bit 0 of PGPDO3
static volatile std::uint16_t* const PGPDO3 =
    reinterpret_cast<volatile std::uint16_t*>(SIUL2_BASE + 0x1706U);

// LED: PTD15 → SIUL2 pin 47 (Port D = pins 32-47, PTD15 = 32 + 15 = 47)
static constexpr unsigned LED_PIN  = 47U;
static constexpr unsigned LED_BIT  = 15U; // bit position within port D PGPDO

static void delay(volatile std::uint32_t count) {
    while (count--) { __asm__ volatile("nop"); }
}

int main() {
    // Enable SIUL2 clock via MC_ME partition 1, COFB1
    *MC_ME_PRTN1_COFB1_CLKEN |= (1U << 3); // SIUL2 is bit 3

    // Configure PTD15 as GPIO output, full drive strength
    // MSCR fields: OBE=1 (output buffer enable), DSE=7 (max drive), MUX=0 (GPIO)
    *mscr(LED_PIN) = (1U << 21)  // OBE
                   | (7U << 3);  // DSE[2:0]

    for (;;) {
        *PGPDO3 |=  (1U << LED_BIT);   // LED on
        delay(500000U);
        *PGPDO3 &= ~(1U << LED_BIT);   // LED off
        delay(500000U);
    }
}
