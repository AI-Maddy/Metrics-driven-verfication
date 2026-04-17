# Gpio HAL — Test Cases

## What is tested
GPIO register access: direction bits, data bits, volatile correctness.

## Why required
Embedded pitfall: missing `volatile` allows the compiler to cache register
reads; hardware tests must verify bit-level correctness.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-HW-GPIO-01 | `setOutput()` sets bit-0 of register | Register coverage | Mock register at 0x00; call `setOutput()`; assert bit-0 == 1 |
| TC-HW-GPIO-02 | `setInput()` clears bit-0 of register | Register coverage | Mock register at 0xFF; call `setInput()`; assert bit-0 == 0 |
| TC-HW-GPIO-03 | Fault injection: corrupted register re-initialises cleanly | Robustness | Set mock register to 0xAA; re-init; assert known state |
| TC-HW-GPIO-04 | Mutation: remove `volatile` → test must detect stale read | Pitfall detection | Replace `volatile` with plain pointer; host test loop reads stale value |
