# CrossCoreSignal — Test Cases

## What is tested
Cross-core signal passing using atomic store/load with acquire-release ordering.

## Why required
Incorrect memory ordering causes stale reads on multi-core hardware; correctness
must be verified under TSan and on real SMP hardware.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SMP-CS-01 | Acquire/release ordering correctness | Prevent stale reads between cores | Writer stores with `release`; reader checks with `acquire`; assert value visible |
| TC-SMP-CS-02 | No data race under concurrent access | TSan must report clean | Spawn writer and reader threads simultaneously under `-fsanitize=thread` |
| TC-SMP-CS-03 | Signal seen within deadline (< 10 µs) | Real-time latency bound | Measure round-trip time with `std::chrono::steady_clock` over 10 000 samples |
| TC-SMP-CS-04 | Mutation: remove `memory_order_release` | Weaker ordering must be caught | Replace with `relaxed`; TSan or custom ordering check must detect fault |
