# 09 — Bootloader (C++)

A minimal bootloader that lives in the first 64 KB of flash and can update the application via UART or CAN FD.

**Goal:** on power-up, check for a pending update; if none, jump to the application at 0x0041_0000.

## What you will learn
- Flash memory programming (C55FMC driver)
- Memory map partitioning (bootloader + app + update slot)
- Jumping to an application: set SP + PC from the app's vector table
- Simple integrity check (CRC32) over the application image

## Memory layout

| Region       | Start        | Size  |
|--------------|-------------|-------|
| Bootloader   | 0x00400000  | 64 KB |
| Application  | 0x00410000  | ~3.9 MB |

## Status
> **TODO** — implement after completing 06-freertos-cpp.
