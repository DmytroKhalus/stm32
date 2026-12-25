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

[Raw PulseView capture](preemptive_scheduling.sr)
