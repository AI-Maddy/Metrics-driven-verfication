# ActiveObject — Test Cases

## What is tested
Active Object pattern: asynchronous message dispatch via internal thread and queue.

## Why required
Incorrect message ordering or missed messages corrupt embedded FSM state; full
queue-dispatch coverage is required.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-EMB-AO-01 | Messages dispatched in FIFO order | Ordering guarantee | Post A, B, C; assert handler called in order A→B→C |
| TC-EMB-AO-02 | `stop()` delivers all pending messages before shutdown | Graceful stop | Post 10 messages then stop; assert all 10 processed |
| TC-EMB-AO-03 | Queue full returns error without blocking | Overflow safety | Fill queue; assert `post()` returns `ERR_FULL` not blocking |
| TC-EMB-AO-04 | TSan clean under concurrent post | Thread safety | 4 threads posting; TSan must report no races |
