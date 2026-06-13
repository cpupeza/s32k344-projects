# 08 — CAN FD (Rust)

CAN FD TX/RX using the `embedded-can` trait and a hand-rolled S32K344 FlexCAN driver.

**Goal:** send a CAN FD frame every second; receive frames and log them over RTT.

## What you will learn
- `embedded-hal` / `embedded-can` trait abstractions
- Writing a peripheral driver in safe Rust
- `defmt` + RTT for no-overhead logging

## Status
> **TODO** — implement after completing 07-blinky-rust.
