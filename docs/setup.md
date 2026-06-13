# Toolchain Setup

## C / C++ (arm-none-eabi-gcc)

### Linux (Ubuntu / Debian)
```bash
sudo apt install gcc-arm-none-eabi binutils-arm-none-eabi cmake ninja-build
arm-none-eabi-gcc --version   # should print 12.x or newer
```

### macOS (Homebrew)
```bash
brew install --cask gcc-arm-embedded
brew install cmake ninja
```

### Windows
Download the [Arm GNU Toolchain](https://developer.arm.com/Tools%20and%20Software/GNU%20Toolchain) installer and add the `bin/` directory to your `PATH`. Install CMake and Ninja separately.

---

## Rust (embedded)

```bash
# Install rustup if not already present
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh

# Add the Cortex-M7 hard-float target
rustup target add thumbv7em-none-eabihf

# Install probe-rs for flashing and debugging
cargo install probe-rs-tools
```

Verify:
```bash
rustc --print target-list | grep thumbv7em
probe-rs --version
```

---

## Debug probe

The FRDM-A-S32K344 / MINI-EVB ships with an on-board **OpenSDA** (DAPLink-compatible) debug probe.

### probe-rs (recommended — works for both C++ and Rust)
```bash
# Flash an ELF
probe-rs download --chip S32K344 build/blinky.elf

# Start a GDB server on port 1337
probe-rs gdb --chip S32K344
```

### J-Link (optional)
If you have a J-Link, install [SEGGER J-Link software](https://www.segger.com/downloads/jlink/) and use `JLinkGDBServer` instead.

### S32 Design Studio (NXP IDE)
Download from [NXP S32 Design Studio](https://www.nxp.com/design/software/development-software/s32-design-studio-ide). The IDE handles flashing via its built-in debug configuration.

---

## Building a C++ project

```bash
cd projects/01-blinky-cpp
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j$(nproc)
# Output: build/blinky.elf  build/blinky.bin  build/blinky.hex
```

## Building a Rust project

```bash
cd projects/07-blinky-rust
cp ../../toolchain/rust/config.toml .cargo/config.toml
cp ../../toolchain/rust/memory.x .
cargo build --release
cargo run --release   # flashes via probe-rs
```

---

## Useful references

- [S32K344 Reference Manual (NXP)](https://www.nxp.com/products/processors-and-microcontrollers/s32-automotive-platform/s32k-general-purpose-and-safety-mcus/s32k344)
- [S32K3 Errata](https://www.nxp.com/products/processors-and-microcontrollers/s32-automotive-platform/s32k-general-purpose-and-safety-mcus/s32k344) — always check before working with a peripheral for the first time
- [probe-rs chip support](https://probe.rs/targets/) — verify S32K344 is listed
- [cortex-m-rt crate](https://docs.rs/cortex-m-rt) — Rust startup/reset handler
- [defmt book](https://defmt.ferrous-systems.com/) — efficient logging for embedded Rust
