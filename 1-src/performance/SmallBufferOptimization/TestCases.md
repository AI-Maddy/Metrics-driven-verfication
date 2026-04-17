# SmallBufferOptimization — Test Cases

## What is tested
Small-buffer optimisation (SBO): stack allocation for small objects, heap for large.

## Why required
SBO correctness requires that both paths produce correct results and that the
stack path avoids heap allocation.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PERF-SBO-01 | Small string (≤ SBO threshold): no heap alloc | Heap freedom | Use allocation-counting allocator; assert 0 heap allocations |
| TC-PERF-SBO-02 | Large string (> threshold): heap allocated correctly | Large path | Exceed threshold; assert string correct and heap count == 1 |
| TC-PERF-SBO-03 | Copy of SBO object produces independent copy | Copy semantics | Modify copy; assert original unchanged |
| TC-PERF-SBO-04 | SBO path ≥ 3× faster than heap path | Performance | Benchmark; assert ratio ≥ 3.0 |
