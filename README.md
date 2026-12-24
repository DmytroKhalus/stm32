# STM32 Bare-Metal Firmware & CRTOS

An educational embedded firmware project for the
STM32F446RE (ARM Cortex-M4), developed from scratch
using register-level C and ARM assembly.

The project focuses on understanding microcontroller
architecture, low-level programming, interrupt handling
and real-time operating system fundamentals without
HAL, CMSIS or external RTOS libraries.

## Hardware & Tools

- STM32 NUCLEO-F446RE
- ARM Cortex-M4
- ARM GNU Toolchain (arm-none-eabi-gcc)
- CMake & Ninja
- OpenOCD, GDB and ST-Link
- VS Code with Cortex-Debug
- 8-channel USB logic analyzer
- PulseView

## Implemented Features

### Bare-Metal Core

- Custom startup code
- Custom linker script
- Interrupt vector table
- Register-level GPIO control
- SysTick timer and interrupt handling
- Basic HardFault handler

### CRTOS — Real-Time Operating System

- Thread Control Block (TCB)
- Static thread registration
- Round-robin thread selection
- Manual stack frame initialization
- PendSV priority configuration
- Initial thread launch using PSP
- Hardware validation using a logic analyzer

## Development Roadmap

- [x] Bare-metal startup and GPIO
- [x] SysTick interrupt handling
- [x] Thread registration
- [x] Round-robin thread selection
- [x] Initial thread context creation
- [x] First thread launch via PendSV
- [ ] Context saving and restoration between threads
- [ ] Preemptive multitasking
- [ ] Thread delay and blocking
- [ ] Synchronization primitives
- [ ] UART driver
- [ ] SPI driver
- [ ] I2C driver
- [ ] W5500 Ethernet communication

## Project Structure

| File | Description |
|---|---|
| startup.c | Startup code and interrupt vector table |
| linker.ld | Memory layout and linker configuration |
| stm32f446.h | Register definitions |
| bsp.c / bsp.h | Board Support Package |
| crtos.c / crtos.h | RTOS kernel |
| main.c | Application and thread examples |
| CMakeLists.txt | Build configuration |

## Build

Requirements: ARM GNU Toolchain, CMake and Ninja.

    cmake -S . -B build -G Ninja
    cmake --build build

The generated executable is `build/firmware.elf`.

## Hardware Validation

The first CRTOS thread successfully controls
the onboard LED. Its output signal was captured
using a logic analyzer.

- Period: approximately 2 seconds
- Frequency: approximately 0.5 Hz
- Duty cycle: approximately 50%

See [Hardware Validation Documentation](docs/crtos-design.md)
for the test setup and captured signal.

## Project Status

Work in progress. This is an educational project
focused on learning embedded systems engineering
and RTOS internals.

## Author

Dmytro Khalus
Gdańsk University of Technology