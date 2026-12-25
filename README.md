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
- Configurable SysTick timer
- Basic HardFault handler

### CRTOS — Real-Time Operating System

- Thread Control Block (TCB)
- Static thread registration
- Independent thread stacks
- Manual stack frame initialization
- PendSV priority configuration
- Initial thread launch using PSP
- Context saving and restoration using ARM assembly
- Cooperative multitasking
- Preemptive round-robin scheduling
- Configurable system tick (currently 1 kHz)
- GPIO-based context switch tracing
- Hardware validation using a logic analyzer

## Development Roadmap

- [x] Bare-metal startup and GPIO
- [x] SysTick interrupt handling
- [x] Thread registration
- [x] Round-robin thread selection
- [x] Initial thread context creation
- [x] First thread launch via PendSV
- [x] Context saving and restoration between threads
- [x] Cooperative multitasking
- [x] Preemptive multitasking
- [x] Hardware validation of thread switching
- [ ] Thread delay and blocking
- [ ] Idle thread
- [ ] Synchronization primitives
- [ ] UART driver
- [ ] SPI driver
- [ ] I2C driver
- [ ] DMA support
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
| docs/ | Hardware validation and design documentation |

## Build

Requirements: ARM GNU Toolchain, CMake and Ninja.

    cmake -S . -B build -G Ninja
    cmake --build build

The generated executable is `build/firmware.elf`.

## Hardware Validation

### Initial Thread Execution

The first CRTOS thread successfully controls the
onboard LED. Its output signal was captured using
a logic analyzer.

- Period: approximately 2 seconds
- Frequency: approximately 0.5 Hz
- Duty cycle: approximately 50%

### Preemptive Scheduling

Two independent threads were executed using
SysTick-driven preemptive round-robin scheduling.

GPIO tracing inside PendSV was used to verify
periodic context switching on real hardware.

| Parameter | Result |
|---|---|
| SysTick frequency | 1 kHz |
| Time slice | Approximately 1 ms |
| Trace signal period | Approximately 2 ms |
| Trace signal frequency | Approximately 500 Hz |
| Duty cycle | Approximately 50% |
| Active threads | 2 |

See [Hardware Validation Documentation](docs/crtos-design.md)
for the test setup, measurements and captured signals.

## Project Status

Work in progress. The kernel currently supports
basic cooperative and preemptive multitasking.

Thread blocking, synchronization and additional
peripheral drivers are planned for future development.

The current context switch implementation does not
support floating-point context preservation.

## Author

Dmytro Khalus

Gdańsk University of Technology