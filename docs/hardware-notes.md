# Hardware Notes — S32K344MINI-EVB / FRDM-A-S32K344

## Board overview (UM12406 Rev 2.0 — FRDM-A-S32K344)

| Item | Detail |
|------|--------|
| MCU | NXP S32K344HMS, dual Cortex-M7 lockstep @ 160 MHz, 4 MB Flash, ASIL-D |
| Form factor | Arduino UNO-compatible headers (JA1, JA3, JA6, J2, J4, J5) |
| Debug — on-board | OpenSDA via MK26 K26 MCU + USB-C |
| Debug — external | 20-pin JTAG Cortex ETM connector (J9, disable JP11 to use) |
| CAN transceiver | TJA1043 (CAN FD 5 Mbit/s) |
| LIN transceiver | TJA1022 (Dual LIN, SAE J2602) |
| Ethernet | KSZ8091RNDIA 100BASE-TX → RJ45 (J7); SABRE connector (J8, DNP) |
| Power | USB-C (5 V via PTN5110 PD PHY, up to 20 V negotiable) |
| Onboard sensors | FXLS8964 accelerometer, P3T1750 temperature sensor |
| Extra memory | 64 MB QSPI Serial NOR Flash |
| Power management | FS26 SBC: +5 V, +3.3 V, +1.5 V rails |

## Key pin assignments (UM12406 Table 1 — verified against schematic)

| Function | MCU Pin | Notes |
|----------|---------|-------|
| RGB LED Red   | PTA29 | D16, Active High |
| RGB LED Green | PTA30 | D16, Active High |
| RGB LED Blue  | PTA31 | D16, Active High |
| User Button 0 | SW2   | Active High |
| User Button 1 | SW3   | Active High |
| UART RX (OpenSDA) | PTA15 – LPUART6_RX | PC serial via USB-C |
| UART TX (OpenSDA) | PTA16 – LPUART6_TX | PC serial via USB-C |
| CAN TX (FlexCAN0) | CAN0_TX | via TJA1043 → J15 CANH/CANL |
| CAN RX (FlexCAN0) | CAN0_RX | via TJA1043 → J15 |
| LIN 1 | LPUART9 | J14-2 |
| LIN 2 | LPUART5 | J14-3 |
| I2C SCL (PD PHY) | PTC7 – LPI2C_SCL | PTN5110 + NX20P3483 |
| I2C SDA (PD PHY) | PTC6 – LPI2C_SDA | PTN5110 + NX20P3483 |
| ADC Potentiometer | USER POT | Rotary, analog input |

> Note: This board uses **LPUART** (not LINFlexD). LINFlexD was the S32K1xx UART peripheral.

## Clock tree (default after reset)

| Source | Frequency | Used for |
|--------|-----------|----------|
| FIRC (internal RC) | 48 MHz | Default core clock after reset |
| PLL0 | up to 160 MHz | Core clock in run mode |
| FXOSC | 40 MHz crystal | PLL reference (if crystal fitted) |

Enable PLL and switch the core before running at full speed — see Reference Manual §Clock Generation Module (CGM).

## SIUL2 MSCR field reference

| Field | Bits | Description |
|-------|------|-------------|
| SSS   | [3:0]  | Source signal select (mux) — 0 = GPIO |
| DSE   | [5:3]  | Drive strength (0=lowest, 7=highest) |
| OBE   | [21]   | Output buffer enable |
| IBE   | [19]   | Input buffer enable |
| PUE   | [13]   | Pull enable |
| PUS   | [12]   | Pull select (0=pull-down, 1=pull-up) |
