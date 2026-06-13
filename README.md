# s32k344-projects

Personal learning projects for the **NXP S32K344MINI-EVB** (aka FRDM-A-S32K344).

**Hardware:** NXP S32K344 — dual Arm Cortex-M7 @ 160 MHz, 4 MB Flash, 512 KB SRAM, 6× CAN FD, LIN, SPI, I2C, UART, ADC, PWM.

**Goals:** learn bare-metal embedded programming in C++, then Rust, building up from GPIO to full automotive peripherals.

---

## Projects

| # | Project | Language | Topics |
|---|---------|----------|--------|
| [01](projects/01-blinky-cpp/) | Blinky | C++ | GPIO, clock enable, linker script, startup |
| [02](projects/02-uart-shell-cpp/) | UART Shell | C++ | LINFlexD, interrupts, ring buffer, printf retarget |
| [03](projects/03-can-fd-cpp/) | CAN FD | C++ | FlexCAN mailboxes, bit-timing, filters |
| [04](projects/04-adc-sensors-cpp/) | ADC + DMA | C++ | SAR ADC, PIT trigger, eDMA |
| [05](projects/05-pwm-motor-cpp/) | PWM Motor | C++ | eMIOS, complementary PWM, PID |
| [06](projects/06-freertos-cpp/) | FreeRTOS | C++ | Tasks, queues, semaphores |
| [07](projects/07-blinky-rust/) | Blinky | Rust | no_std, cortex-m-rt, probe-rs |
| [08](projects/08-can-fd-rust/) | CAN FD | Rust | embedded-can trait, defmt |
| [09](projects/09-bootloader/) | Bootloader | C++ | Flash programming, memory map, CRC32 |

---

## Repository layout

```
toolchain/
  cmake/          arm-none-eabi CMake toolchain + helpers
  rust/           memory.x + .cargo/config.toml template
common/
  linker/         s32k344.ld — shared linker script
  startup/        startup_s32k344.cpp — vector table, Reset_Handler
projects/
  NN-name/
    CMakeLists.txt  (C++ projects)
    Cargo.toml      (Rust projects)
    src/
    README.md
docs/
  setup.md          Toolchain install guide
  hardware-notes.md Pin assignments, clock tree, register reference
```

---

## Quick start

### Prerequisites
See [docs/setup.md](docs/setup.md) for full installation instructions.

```bash
# C++
sudo apt install gcc-arm-none-eabi cmake ninja-build

# Rust
rustup target add thumbv7em-none-eabihf
cargo install probe-rs-tools
```

### Build & flash project 01

```bash
cd projects/01-blinky-cpp
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
probe-rs download --chip S32K344 build/blinky.hex --format Hex
```

---

## References

- [S32K344 product page — NXP](https://www.nxp.com/products/processors-and-microcontrollers/s32-automotive-platform/s32k-general-purpose-and-safety-mcus/s32k344)
- [S32K3 Reference Manual (login required)](https://www.nxp.com)
- [probe-rs](https://probe.rs)
- [cortex-m-rt](https://docs.rs/cortex-m-rt)
- [defmt](https://defmt.ferrous-systems.com)
