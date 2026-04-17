# System ThreadSafeCounter — Test Cases

## What is tested
Mutex-protected thread-safe counter correctness and TSan compliance.

## Why required
An unlocked counter loses increments under concurrency; this is the canonical
race-condition demonstration.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SYS-TSC-01 | 100 threads × 1 000 increments = 100 000 | Correctness | Spawn 100 threads; join; assert `get() == 100 000` |
| TC-SYS-TSC-02 | TSan clean under concurrent increment | Race freedom | Same test under `-fsanitize=thread`; no error |
| TC-SYS-TSC-03 | `get()` returns current value without data race | Read safety | Read while writing threads active; TSan clean |
| TC-SYS-TSC-04 | Mutation: remove `lock_guard` → race detected | Mutation | Remove lock; TSan must report data race |
