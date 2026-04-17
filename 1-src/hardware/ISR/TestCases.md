# CounterISR — Test Cases

## What is tested
ISR-safe counter: correct increment under simulated interrupt calls.

## Why required
ISR functions must be noexcept and re-entrant; a single heap allocation or
throw corrupts the embedded call stack.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-HW-ISR-01 | Single call increments counter to 1 | Basic increment | `handleInterrupt()`; assert `value() == 1` |
| TC-HW-ISR-02 | 1 million calls without overflow (32-bit counter) | Stress | Call 1 M times; assert `value() == 1000000` |
| TC-HW-ISR-03 | `handleInterrupt` is `noexcept` | Static guarantee | `static_assert(noexcept(isr.handleInterrupt()))` |
| TC-HW-ISR-04 | Mutation: add exception throw in handler → static assert fails | Pitfall detection | Remove `noexcept`; assert compile-time violation caught |
