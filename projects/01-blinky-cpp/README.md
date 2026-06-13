# 01 — Blinky (C++)

Bare-metal LED blink with no SDK or HAL. Directly writes to SIUL2 registers.

**Goal:** prove the toolchain works end-to-end — compile, link, flash, see the LED toggle.

## What you will learn
- How the Cortex-M7 boots (vector table, Reset_Handler, .data/.bss init)
- How to enable a peripheral clock via MC_ME
- SIUL2 pin mux and GPIO output registers on S32K344

## Hardware
| Signal | MCU pin | Board header |
|--------|---------|--------------|
| LED    | PTD15   | On-board LED (green) |

## Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Output: `build/blinky.elf`, `build/blinky.bin`, `build/blinky.hex`

## Flash

```bash
# J-Link / OpenSDA via probe-rs
probe-rs download --chip S32K344 build/blinky.hex --format Hex

# Or via S32 Design Studio: File → Import → Existing project
```

## Next step
[02-uart-shell-cpp](../02-uart-shell-cpp/) — add a UART debug console.
