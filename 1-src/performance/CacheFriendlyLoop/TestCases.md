# CacheFriendlyLoop — Test Cases

## What is tested
Row-major vs column-major traversal cache performance.

## Why required
Column-major access on row-major storage causes L1 miss on every element; the
difference must be measurable and taught.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PERF-CFL-01 | Row-major traversal produces correct sum | Correctness | 1000×1000 matrix; sum rows; assert == known value |
| TC-PERF-CFL-02 | Column-major traversal produces same sum | Correctness | Same matrix; sum columns; assert equal |
| TC-PERF-CFL-03 | Row-major is ≥ 3× faster than column-major | Performance | Time both; assert ratio ≥ 3.0 |
| TC-PERF-CFL-04 | Cache miss rate lower for row-major | Architecture | `perf stat -e L1-dcache-load-misses`; row < column × 0.2 |
