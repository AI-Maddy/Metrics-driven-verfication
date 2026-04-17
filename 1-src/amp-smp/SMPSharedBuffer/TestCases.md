# SMPSharedBuffer — Test Cases

## What is tested
SMP-safe shared buffer using `std::atomic` with acquire-release semantics.

## Why required
Missing memory barriers corrupt reads on weakly-ordered architectures (ARM, POWER).

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SMP-SB-01 | Write then read returns same value | Basic correctness | Single-thread: `write(42)`; assert `read() == 42` |
| TC-SMP-SB-02 | Concurrent write + read under TSan is clean | Race freedom | Two threads: one writing loop, one reading loop; TSan must not report race |
| TC-SMP-SB-03 | Reader never observes partial write | Atomicity | Verify 64-bit value never splits across two 32-bit halves |
| TC-SMP-SB-04 | Mutation: `memory_order_relaxed` instead of `release` | Weaker ordering detected | Replace ordering; concurrent test must fail or TSan flag |
