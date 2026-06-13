# 06 — FreeRTOS (C++)

Multi-tasking with FreeRTOS: tasks, queues, semaphores, and software timers.

**Goal:** run three tasks (LED blink, UART logger, CAN FD sender) with proper synchronisation.

## What you will learn
- FreeRTOS port for Cortex-M7 (configures SysTick + PendSV)
- Task creation and priorities
- Queue-based inter-task communication
- Stack overflow detection with uxTaskGetStackHighWaterMark

## Dependencies
- FreeRTOS kernel (add as git submodule under `third_party/FreeRTOS-Kernel`)

## Status
> **TODO** — implement after completing 05-pwm-motor-cpp.
