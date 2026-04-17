# BranchPrediction — Test Cases

## What is tested
Branch prediction impact: sorted vs unsorted loop comparison.

## Why required
Branch-misprediction is a common performance pitfall; the demonstration must be
reproducible and quantifiable.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PERF-BP-01 | Sorted-array version produces correct sum | Correctness | Sum sorted array; assert == reference value |
| TC-PERF-BP-02 | Unsorted-array version produces same sum | Correctness | Same data, unsorted; assert sum identical |
| TC-PERF-BP-03 | Sorted is measurably faster than unsorted (≥ 20 %) | Performance | Time both over 10 M elements; assert ratio ≥ 1.2 |
| TC-PERF-BP-04 | `perf stat` shows fewer branch-misses for sorted | Architecture | Branch-miss rate sorted < 1 %, unsorted > 40 % |
