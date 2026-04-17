---
title: Embedded Core
icon: material/chip
---

# :electric_plug: Embedded Core

| Module | Key Test Obligations |
|--------|---------------------|
| `ActiveObject` | FIFO dispatch, graceful stop, queue overflow, TSan clean |
| `HAL/GPIO` | setOutput/setInput bit verification, mock register, volatile proof |
| `Registers/MMIO` | write/read roundtrip, setBits, clearBits, volatile qualifier |
| `StateMachines/TableDrivenFSM` | Valid transition, illegal event guard, entry action, full matrix |
