# MPMCQueue — Test Cases

## What is tested
Multi-producer multi-consumer lock-free queue correctness and throughput.

## Why required
MPMC queues are foundational in real-time pipelines; a single reordering bug
corrupts all downstream processing.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-CON-MQ-01 | FIFO order preserved with single producer/consumer | Order correctness | Push 1–100; pop and assert sequence monotonically increases |
| TC-CON-MQ-02 | 4 producers × 4 consumers: all items delivered exactly once | No loss, no duplication | 4P × 4C × 10 K items; assert count == 160 K and no duplicates |
| TC-CON-MQ-03 | TSan reports no data races | Thread safety | Run stress test under `-fsanitize=thread` |
| TC-CON-MQ-04 | `try_dequeue` on empty queue returns false | Non-blocking contract | Call `try_dequeue` with empty queue; assert `false` returned |
