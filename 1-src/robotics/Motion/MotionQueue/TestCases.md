# MotionQueue — Test Cases

## What is tested
Motion command queue: enqueue waypoints, execute in FIFO order, abort on fault.

## Why required
Out-of-order motion commands cause unexpected robot behaviour and potential collisions.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-ROB-MQ-01 | Commands executed in FIFO order | Order | Enqueue A, B, C; execute; assert A then B then C dispatched |
| TC-ROB-MQ-02 | `abort()` stops execution and clears queue | Emergency stop | Execute, abort; assert queue empty, motion stopped |
| TC-ROB-MQ-03 | Queue full returns error without blocking | Overflow | Fill queue; assert `enqueue()` returns `ERR_FULL` |
| TC-ROB-MQ-04 | TSan clean under concurrent enqueue | Thread safety | 2 producers enqueue; TSan must not report race |
