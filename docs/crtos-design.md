# CRTOS — Hardware Validation

## Hardware Test Setup

- NUCLEO-F446RE development board
- 8-channel, 24 MHz USB logic analyzer
- PulseView
- CH1 connected to PA5 (D13)
- Common GND connection

![Hardware setup](image-1.png)

## First Thread Execution

The initial thread was successfully launched
through PendSV using the Process Stack Pointer (PSP).

![Logic analyzer capture](image.png)

## Measurement Results

| Parameter | Measured value |
|---|---|
| Period | ~2 s |
| Frequency | ~0.5 Hz |
| Duty cycle | ~50% |
| Sampling rate | 100 kHz |

The measured signal confirms successful execution
of the LED task.


## Preemptive Round-Robin Scheduling

Preemptive multitasking was implemented using
SysTick and PendSV on the STM32F446RE.

SysTick requests a context switch every 1 ms.
PendSV saves and restores the thread context.

### Hardware Verification

- CH1: PA6 — Thread 1
- CH2: PA7 — Thread 2
- Sampling rate: 20 kHz

![Preemptive scheduling](image-2.png)

### Measurement Results

| Parameter | Measured value |
|---|---|
| Time slice | ~1 ms |
| Signal period | ~2 ms |
| Frequency | ~500 Hz |
| Duty cycle | ~50% |

The complementary GPIO signals confirm periodic
round-robin switching between two threads.

[Raw PulseView capture](preemptive_scheduling.sr)

