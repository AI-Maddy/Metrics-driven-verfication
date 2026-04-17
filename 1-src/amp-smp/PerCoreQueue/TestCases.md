# PerCoreQueue — Test Cases

## What is tested
Per-CPU queue that avoids cache-line contention by keeping enqueue/dequeue local.

## Why required
False sharing between cores degrades throughput; per-core isolation must be
demonstrated under stress.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SMP-PQ-01 | Enqueue and dequeue on same core returns correct value | Basic correctness | Single-threaded push/pop; assert FIFO order |
| TC-SMP-PQ-02 | No false sharing detected | Cache-line isolation | `perf stat -e cache-misses` before and after; ratio must not degrade |
| TC-SMP-PQ-03 | Work-stealing from idle core delivers all items | Completeness | Pin producer to core-0, consumer to core-1; all N items received |
| TC-SMP-PQ-04 | Stress: 1 M ops per core, no lost items | Data integrity | 4 threads × 250 K ops; `sum(dequeued) == sum(enqueued)` |
