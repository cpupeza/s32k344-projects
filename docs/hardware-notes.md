# Hardware Notes — S32K344MINI-EVB / FRDM-A-S32K344

## Board overview

| Item | Detail |
|------|--------|
| MCU | NXP S32K344 — dual Cortex-M7 @ 160 MHz, 4 MB Flash, 512 KB SRAM |
| Form factor | Arduino UNO-compatible headers |
| Debug probe | On-board OpenSDA (DAPLink firmware) |
| CAN transceiver | TJA1443AT (CAN FD, up to 8 Mbit/s data phase) |
| Power | USB (5 V) or external 5–12 V via barrel jack |

## Key pin assignments (verify against schematic)

| Function | MCU Pin | Arduino Header |
|----------|---------|---------------|
| LED (green) | PTD15 | — (on-board) |
| USER button | PTA25 | — (on-board) |
| UART TX (LINFlexD0) | PTA3  | D1 |
| UART RX (LINFlexD0) | PTA2  | D0 |
| CAN FD TX (FlexCAN0) | PTA7  | — |
| CAN FD RX (FlexCAN0) | PTA6  | — |
| SPI MOSI (LPSPI0) | PTB2  | D11 |
| SPI MISO (LPSPI0) | PTB3  | D12 |
| SPI SCK  (LPSPI0) | PTB0  | D13 |
| I2C SDA  (LPI2C0)  | PTA15 | A4 |
| I2C SCL  (LPI2C0)  | PTA16 | A5 |
| ADC0_AN0          | PTA0  | A0 |

> Always cross-check against the official schematic PDF from NXP before wiring anything.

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
