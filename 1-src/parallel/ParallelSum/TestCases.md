# ParallelSum — Test Cases

## What is tested
Parallel sum using `std::reduce(std::execution::par)`.

## Why required
Non-associative floating-point reduction order can change results; correctness
and performance must both be verified.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAR-PS-01 | Sum of [1…N] equals N*(N+1)/2 | Correctness | N = 10000; assert integer sum exact |
| TC-PAR-PS-02 | Sum of empty vector is 0 | Edge case | Empty input; assert 0 |
| TC-PAR-PS-03 | Result within 1e-3 relative error of serial sum (float) | Numerical | Random float vector; compare parallel vs serial |
| TC-PAR-PS-04 | Throughput ≥ 2× serial for 10 M elements on 4 cores | Performance | Time both; assert speedup ≥ 2.0 |
