# Singleton — Test Cases

## What is tested
Thread-safe Meyers singleton: single-instance guarantee, copy prevention, thread-safe initialisation.

## Why required
Multiple instances of a resource manager or configuration object cause
divergent state; single-instance guarantee must be proven.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-SNG-01 | Two calls to `instance()` return same address | Uniqueness | Assert `&a == &b` |
| TC-PAT-SNG-02 | Value written via one reference visible via another | Shared state | `setValue(42)`; assert `getValue() == 42` via different call |
| TC-PAT-SNG-03 | Copy construction deleted | Non-copyable | `static_assert(!std::is_copy_constructible_v<Singleton>)` |
| TC-PAT-SNG-04 | 8 threads simultaneously calling `instance()` all get same pointer | Thread safety | Concurrent init; assert all pointers equal |
