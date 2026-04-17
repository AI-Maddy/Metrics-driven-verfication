# ISR-SafeCounter — Test Cases

## What is tested
ISR-safe counter using `volatile` and critical-section protection.

## Why required
Non-atomic increment on 32-bit counter produces torn reads on 8/16-bit
architectures; correctness must be verified.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RT-ISC-01 | Single increment returns 1 | Basic | `increment()`; assert `value() == 1` |
| TC-RT-ISC-02 | 1 million increments without loss | Stress | Call 1 M times; assert `value() == 1000000` |
| TC-RT-ISC-03 | `volatile` qualifier present | Compile | `static_assert` or type inspection confirms `volatile` |
| TC-RT-ISC-04 | Read from main context is consistent with increment | Atomicity | Simulate interrupt + main; assert no torn read |
