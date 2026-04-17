---
title: Fault Injection
icon: material/needle
tags: [FaultInjection, Safety]
---

# :syringe: Fault Injection

> Fault injection makes the untestable testable — you can't wait for hardware to fail.

| Module | Injected Fault | Detection |
|--------|---------------|-----------|
| `SensorFaultInjector` | Corrupt sensor reading | FSM enters fault state |
| `CommFaultInjector` | Drop / corrupt message | Retransmission triggered |
| `TimingFaultInjector` | Add artificial latency | Deadline miss detected |
| `MemoryFaultInjector` | Flip bits in buffer | CRC mismatch or parity error |

!!! example "Usage in TMR Voter Integration Test"
    ```cpp
    FaultInjector fi(0, 99);  // channel 0 → fault value 99
    fi.activate();
    auto out = tmrVote(fi.inject(0,10), fi.inject(1,10), fi.inject(2,10));
    EXPECT_EQ(out.result, VoteResult::SINGLE_FAULT);
    EXPECT_EQ(out.faultyChannel, 0);
    ```
