# Parallel ThreadPool — Test Cases

## What is tested
Work-stealing thread pool for parallel task execution.

## Why required
Work-stealing pools can lose tasks or execute them out of order; stress tests
expose these bugs.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAR-TP-01 | 10 000 tasks submitted; all complete | Completeness | Atomic counter; assert == 10 000 after `wait()` |
| TC-PAR-TP-02 | Results from `std::future` are correct | Return values | Submit `() -> int`; collect futures; assert all expected values |
| TC-PAR-TP-03 | No starvation: all worker threads execute tasks | Fairness | Track per-thread count; assert each thread executes ≥ 1 task |
| TC-PAR-TP-04 | TSan clean under concurrent submit | Thread safety | Submit from 4 threads simultaneously; TSan clean |
