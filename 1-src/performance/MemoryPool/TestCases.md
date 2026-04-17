# MemoryPool — Test Cases

## What is tested
Fixed-size memory pool: allocation, deallocation, fragmentation avoidance.

## Why required
Dynamic allocation in real-time systems causes non-deterministic latency; a pool
must be proven faster and bounded.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PERF-MP-01 | Allocate N blocks; all unique non-null pointers | Correctness | Allocate pool capacity; assert distinct non-null addresses |
| TC-PERF-MP-02 | Allocate beyond capacity returns nullptr | Overflow | Allocate capacity + 1; assert last == nullptr |
| TC-PERF-MP-03 | Deallocate then reallocate succeeds | Recycle | Alloc, free, alloc; assert second pointer non-null |
| TC-PERF-MP-04 | Pool alloc ≥ 5× faster than `new` per block | Performance | Time 100 K alloc/free cycles; assert ratio ≥ 5 |
