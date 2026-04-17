---
title: System Threading
icon: material/lightning-bolt
tags: [Concurrency, TSan]
---

# :lightning: System Threading

| Module | Key Test Obligations |
|--------|---------------------|
| `ProducerConsumerQueue` | FIFO, push blocks on full, pop blocks on empty, TSan clean |
| `ReaderWriterCache` | Read returns written value, concurrent reads parallel, writer exclusive, TSan clean |
| `DeadlockPitfall` | Unsafe order: hang within 1s; consistent order: no hang; std::lock fix; TSan report |
| `ThreadSafeCounter` | 100 threads × 1000 = 100000, TSan clean, get() safe, mutation: remove lock → race |
