# DTCStore — Test Cases

## What is tested
Diagnostic Trouble Code (DTC) store: set, clear, enumerate DTCs with fault counters.

## Why required
OBD-II / UDS compliance requires correct DTC lifecycle management for ECU diagnostics.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-AUT-DTC-01 | `set(code)` increments fault counter | Counter management | Set same DTC 3 times; assert counter == 3 |
| TC-AUT-DTC-02 | `clear(code)` removes DTC and resets counter | Clearing semantics | Set then clear; assert `isPresent(code) == false` |
| TC-AUT-DTC-03 | `getAll()` returns only active DTCs | Enumeration correctness | Set A, B; clear A; assert getAll returns only {B} |
| TC-AUT-DTC-04 | Store capacity boundary: max + 1 returns overflow error | Capacity safety | Fill to `MAX_DTC`; assert next `set()` returns `ERR_FULL` |
