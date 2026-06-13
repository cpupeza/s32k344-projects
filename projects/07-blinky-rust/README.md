# 07 — Blinky (Rust)

The same LED blink as project 01, but in `no_std` Rust using the `cortex-m` + `cortex-m-rt` crates.

**Goal:** prove the Rust embedded toolchain works — compile, link via `memory.x`, flash with `probe-rs`.

## What you will learn
- `no_std` + `no_main` Rust for bare-metal
- `cortex-m-rt` entry point and vector table
- PAC (Peripheral Access Crate) vs. direct register writes
- `probe-rs` flash and debug workflow

## Setup

```bash
rustup target add thumbv7em-none-eabihf
cargo install probe-rs-tools
cp ../../toolchain/rust/config.toml .cargo/config.toml
cp ../../toolchain/rust/memory.x .
cargo build --release
cargo run --release    # flashes via probe-rs
```

## Status
> **TODO** — implement after completing 06-freertos-cpp.
