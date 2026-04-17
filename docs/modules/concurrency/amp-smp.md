---
title: AMP / SMP
icon: material/lightning-bolt
tags: [Concurrency, TSan]
---

# :lightning: AMP / SMP

| Module | Key Test Obligations |
|--------|---------------------|
| `CrossCoreSignal` | acquire/release correct, TSan clean, round-trip < 10µs, mutation: relaxed caught |
| `NUMAAllocator` | Buffer on correct NUMA node, 1B–1GB sizes, no leak, cross-node fallback |
| `PerCoreQueue` | FIFO same core, no false sharing, work-steal delivers all, 1M ops no loss |
| `SMPSharedBuffer` | Write→read same value, TSan clean, no partial write, mutation: relaxed caught |
