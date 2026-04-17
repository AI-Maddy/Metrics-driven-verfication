# FalseSharing — Test Cases

## What is tested
False-sharing demonstration: per-thread counter with and without padding.

## Why required
False-sharing is invisible to correctness tests but degrades throughput 5-10×;
performance regression tests must guard it.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAR-FS-01 | Unpadded counters: each thread increments its own slot correctly | Correctness | 4 threads × 1 M increments; assert each counter == 1 M |
| TC-PAR-FS-02 | Padded counters are faster than unpadded (throughput) | Performance | Time both; assert padded runtime < unpadded × 0.5 |
| TC-PAR-FS-03 | Cache-miss rate lower with padding | Micro-architecture | `perf stat -e L1-dcache-load-misses`; ratio padded/unpadded < 0.2 |
| TC-PAR-FS-04 | `alignas(64)` applied to padded struct | Layout | `static_assert(alignof(PaddedCounter) == 64)` |
