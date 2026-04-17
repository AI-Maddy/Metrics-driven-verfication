---
title: Concurrency Primitives
icon: material/lightning-bolt
tags: [Concurrency, TSan]
---

# :lightning: Concurrency Primitives

| Module | Key Test Obligations |
|--------|---------------------|
| `CancellationToken` | Initial false, cancel→true, worker stops within 100ms, idempotent cancel |
| `MPMCQueue` | FIFO single P/C, 4P×4C×10K no loss/dup, TSan clean, try_dequeue empty |
| `RWLock` | Concurrent reads non-blocking, writer exclusive, no writer starvation, TSan clean |
| `ThreadPool` | 1000 tasks complete, shutdown delivers queued, exception isolated, TSan clean |
