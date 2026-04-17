---
title: Embedded OS
icon: material/chip
---

# :computer: Embedded OS

| Module | Key Test Obligations |
|--------|---------------------|
| `CooperativeScheduler` | Task period enforcement, preemption order, idle task |
| `GPIO HAL` | Direction bit, data bit, fault injection recovery |
| `ADCDriver` | Conversion start, result read, timeout detection |
| `ISRQueue` | FIFO under ISR load, overflow flag, no blocking |
