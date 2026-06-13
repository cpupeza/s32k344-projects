# 04 — ADC + DMA (C++)

Read an analog sensor (e.g. potentiometer or NTC thermistor) using the SAR ADC with DMA transfer.

**Goal:** continuous ADC conversion triggered by a PIT timer, results moved to a buffer by eDMA — CPU is free.

## What you will learn
- SAR ADC calibration and conversion modes
- PIT timer as ADC trigger
- eDMA scatter-gather for ADC result buffering

## Status
> **TODO** — implement after completing 03-can-fd-cpp.
