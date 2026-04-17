---
title: Real-Time Systems
icon: material/chip
---

# :stopwatch: Real-Time Systems

| Module | Key Test Obligations |
|--------|---------------------|
| `DeadlineMonitor` | No-miss, miss-detected, counter accumulates, reset |
| `ISR-SafeCounter` | Single increment, 1M stress, noexcept static assert |
| `JitterMeasurement` | Zero jitter, known ±100µs, P99, spike alert |
| `PriorityInversion` | Pitfall: medium delays high; Fix: inheritance, TSan clean |
| `RingBuffer (RT)` | FIFO, full returns false, empty returns false, WCET < 500ns |
| `SafetyInterlock` | All true → permit; single false → block; MC/DC; no bypass |
| `Scheduler` | Priority order, periodic timing, deadline miss, idle |
| `Watchdog` | Kick cycle, expiry trigger, callback once, early-kick timing |
