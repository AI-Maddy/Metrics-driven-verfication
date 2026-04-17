# ProducerConsumerQueue — Test Cases

## What is tested
Bounded producer-consumer queue with blocking `push`/`pop` using condition variables.

## Why required
Missed `notify_one` causes consumer to sleep indefinitely; stress tests
expose missed wakeups.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SYS-PCQ-01 | FIFO order preserved under single P/C | Order | Push 1–100; pop; assert monotonic sequence |
| TC-SYS-PCQ-02 | Producer blocks on full queue; unblocks after consumer pops | Blocking push | Fill queue; producer blocks; consumer pops; producer unblocks |
| TC-SYS-PCQ-03 | Consumer blocks on empty queue; unblocks after producer pushes | Blocking pop | Start consumer first; producer pushes; consumer unblocks |
| TC-SYS-PCQ-04 | TSan clean under concurrent P/C stress | Thread safety | 2 P × 2 C × 100 K items; TSan must not flag |
