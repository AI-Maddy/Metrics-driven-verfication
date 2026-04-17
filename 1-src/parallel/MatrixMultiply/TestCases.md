# MatrixMultiply — Test Cases

## What is tested
Parallel matrix multiplication using `std::execution::par`.

## Why required
Parallel matrix code must produce numerically identical results to the serial
reference and must not data-race.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAR-MM-01 | 4×4 identity × A == A | Correctness | Multiply by identity; assert element-wise difference < 1e-6 |
| TC-PAR-MM-02 | Random 100×100 result matches serial reference | Numerical | Compare parallel vs serial outputs; max absolute diff < 1e-6 |
| TC-PAR-MM-03 | TSan clean under parallel execution | Thread safety | Run under `-fsanitize=thread` |
| TC-PAR-MM-04 | Speedup ≥ 1.5× on 4-core machine | Performance | Measure wall time; assert speedup ≥ 1.5 |
