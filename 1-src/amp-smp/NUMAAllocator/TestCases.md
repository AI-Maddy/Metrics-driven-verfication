# NUMAAllocator — Test Cases

## What is tested
NUMA-aware memory allocation that keeps data local to the requesting CPU node.

## Why required
Off-node accesses inflate cache-miss latency by 2-4×; allocator locality must
be verified before deploying to NUMA servers.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SMP-NA-01 | Allocated buffer resides on correct NUMA node | Locality guarantee | `numa_move_pages` / `mbind` check after allocation |
| TC-SMP-NA-02 | Allocation succeeds for sizes 1 B – 1 GB | Range coverage | Parameterised test over powers-of-two sizes |
| TC-SMP-NA-03 | Deallocation releases memory without leak | Resource safety | Valgrind / ASan run; heap-in-use must be 0 after free |
| TC-SMP-NA-04 | Cross-node fallback when node is full | Resilience | Fill node-0 then request on node-0; must succeed from node-1 |
