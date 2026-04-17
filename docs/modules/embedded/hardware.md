---
title: Hardware HAL
icon: material/chip
---

# :wrench: Hardware HAL

| Module | Key Test Obligations |
|--------|---------------------|
| `Gpio HAL` | setOutput bit-0, setInput bit-0, fault recovery, volatile proof |
| `CounterISR` | Single call, 1M stress, noexcept static_assert, mutation |
| `MotorController FSM` | Stopped→Running, Running→Stopped, fault always wins, no double-start |
