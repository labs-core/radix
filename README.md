# radix

[![CI](https://github.com/labs-core/radix/actions/workflows/ci.yml/badge.svg)](https://github.com/labs-core/radix/actions/workflows/ci.yml)
![Standard](https://img.shields.io/badge/C-C11%20%2B%20ARMv7E--M-blue)
![License](https://img.shields.io/badge/license-AGPL--3.0--or--later-green)

Bare-metal startup and runtime framework for ARM Cortex-M4 (STM32F411CEUx) in C11 and ARMv7E-M assembly.

## Purpose

Initializes the main stack pointer, configures the STM32F411CEUx RCC and PLL to 100 MHz from a 25 MHz HSE oscillator (PLLM=25, PLLN=200, PLLP=2, 2 flash wait states, AHB=/1, APB1=/2, APB2=/1), relocates `.data`, zeroes `.bss`, and branches to `hook()`. Defines the full STM32F411CEUx interrupt vector table with weak aliases to a halt handler and maps 512 KB flash (`0x08000000`) and 128 KB SRAM (`0x20000000`) in `build/linker/F411.ld`. Targets bare-metal STM32F411CEUx silicon with no C standard library; host builds cross-compile firmware images only.

## Installation

Required tools:

- LLVM (`clang`, `ld.lld`, `llvm-objcopy`, `llvm-objdump`) with `arm-none-eabi` target support
- GNU Make and POSIX utilities (`find`, `mkdir`)
- Optional: OpenOCD (ST-Link), `arm-none-eabi-gdb`, `cppcheck`, `uncrustify`

Build firmware images from `build/`:

```sh
cd build
make
```

## Usage

Primary targets (executed from `build/`):

- `make` — builds `images/RDX.elf`, `images/RDX.bin`, `images/RDX.dump`, and `images/RDX.map`.
- `make clean` — removes `objects/` and `images/`.
- `make flash` / `make flash_bin` — programs the target over ST-Link via OpenOCD.
- `make debug` / `make gdb` / `make gdbtui` — starts OpenOCD and attaches `arm-none-eabi-gdb` on `localhost:3333`.
- `make cppcheck` / `make uncrustify` — runs static analysis or formats sources.

Minimal build example (in a POSIX shell with LLVM on `PATH`):

```sh
cd build
make
```

Expected artifacts in `build/images/`:

```text
RDX.bin   (raw flash binary, 616 bytes)
RDX.elf   (ELF image with debug symbols)
RDX.dump  (disassembly listing)
RDX.map   (linker memory map)
```

## Contributing

Read [CONTRIBUTING.md](CONTRIBUTING.md) before opening a pull request. All contributions require acceptance of the [Core Labs Contributor License Agreement](https://core.onl/cla/).

## License

GNU Affero General Public License v3.0 or later (`AGPL-3.0-or-later`) for original files authored by Core Labs.

Copyright (C) 2025-2026 Manoel Augusto de Souza Serafim - Core Labs.

See [LICENSE](LICENSE) for the full license text. Third-party files — specifically the CMSIS device header `code/hal/cmsis/stm32f411xe.h` and vendor reference manuals under `docs/` — are excluded from this license and retain their respective upstream copyrights and licenses.
