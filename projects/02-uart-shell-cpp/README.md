# 02 — UART Shell (C++)

Interactive serial console over LINFlexD (UART mode).

**Goal:** retarget `printf` to UART; implement a simple command parser over interrupt-driven RX.

## What you will learn
- LINFlexD peripheral in UART mode, baud-rate calculation
- TX polling vs. RX interrupt + ring buffer
- Retargeting `_write` so `printf` goes to UART

## Status
> **TODO** — implement after completing 01-blinky-cpp.
