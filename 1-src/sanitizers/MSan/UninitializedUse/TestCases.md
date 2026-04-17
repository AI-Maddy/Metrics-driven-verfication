# MSan UninitializedUse — Test Cases

## What is tested
Uninitialised-memory use pitfall and MSan detection.

## Why required
Reads from uninitialised memory produce non-deterministic results; MSan
must be shown to catch them reliably.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SAN-MS-01 | Initialised variable used: MSan clean | Baseline | Initialise and use; run under `-fsanitize=memory`; no error |
| TC-SAN-MS-02 | Uninitialised `int` used in condition: MSan reports | Detection | `int x; if(x) {…}` without init; assert MSan `use-of-uninitialized-value` |
| TC-SAN-MS-03 | `calloc` (zero-initialised) is clean | Safe allocation | `calloc` instead of `malloc`; MSan clean |
| TC-SAN-MS-04 | MSan error report contains variable declaration line | Diagnostics | Assert error output includes source file:line |
