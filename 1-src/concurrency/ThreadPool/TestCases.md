# ThreadPool — Test Cases

## What is tested
Thread pool: task submission, execution, and graceful shutdown.

## Why required
Thread-pool bugs (missed tasks, crashes on shutdown) are common and hard to reproduce; explicit stress tests are required.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-CON-TP-01 | Submit 1000 tasks; all execute exactly once | Completeness | Atomic counter incremented by each task; assert == 1000 after join |
| TC-CON-TP-02 | `shutdown()` completes all queued tasks before terminating | Graceful shutdown | Queue 500 tasks then shutdown; assert counter == 500 |
| TC-CON-TP-03 | Exception in task does not crash pool | Fault isolation | Submit task that throws; pool must continue serving other tasks |
| TC-CON-TP-04 | TSan clean during concurrent submit + execute | Thread safety | Parallel submit from 4 threads while pool runs; TSan clean |
