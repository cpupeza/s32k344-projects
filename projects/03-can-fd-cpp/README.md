# 03 — CAN FD (C++)

Send and receive CAN FD frames using the S32K344's FlexCAN peripheral.

**Goal:** configure two mailboxes (TX + RX), send a frame every 100 ms, receive and echo it back.

## What you will learn
- CAN FD mailbox configuration, bit-timing (nominal + data phase)
- Message filters and masks
- TX/RX via polling, then via interrupt

## Hardware
Connect the CAN transceiver on the board (TJA1443 or similar) to a CAN analyser (e.g. PCAN-USB).

## Status
> **TODO** — implement after completing 02-uart-shell-cpp.
