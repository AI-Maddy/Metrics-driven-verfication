---
title: Parallel Algorithms
icon: material/lightning-bolt
tags: [Concurrency, TSan]
---

# :lightning: Parallel Algorithms

| Module | Key Test Obligations |
|--------|---------------------|
| `ParallelSum` | Sum [1..N] = N(N+1)/2, empty→0, float relative error<1e-3, speedup≥2× |
| `MatrixMultiply` | Identity×A==A, random 100×100 vs serial, TSan clean, speedup≥1.5× |
| `FalseSharing` | Each thread's counter correct, padded faster, cache-miss ratio, alignas(64) |
| `ThreadPool (parallel)` | 10K tasks complete, futures correct, all workers execute, TSan clean |
