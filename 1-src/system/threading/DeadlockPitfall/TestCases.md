# DeadlockPitfall — Test Cases

## What is tested
Deadlock pitfall: two threads lock mutexes in opposite order.

## Why required
Deadlocks are silent (hang, not crash); the demonstration must reliably show the
problem and the fix (consistent lock ordering / `std::lock`).

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SYS-DL-01 | Unsafe lock order: threads hang within 1 s | Pitfall | Spawn threads with opposite order; assert deadlock detected via timeout |
| TC-SYS-DL-02 | Consistent lock order: no deadlock in 5 s stress | Fix | Fix order; assert both threads complete |
| TC-SYS-DL-03 | `std::lock` fix: TSan clean and no hang | Std::lock | Use `std::lock(m1, m2)`; assert clean run |
| TC-SYS-DL-04 | Thread sanitizer reports deadlock in unsafe version | TSan | Run unsafe under TSan; assert deadlock report |
