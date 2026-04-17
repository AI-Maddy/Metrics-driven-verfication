# Realtime RingBuffer — Test Cases

## What is tested
Lock-free ring buffer for single-producer single-consumer (SPSC) real-time use.

## Why required
SPSC buffers used in audio/control loops must be verified for correctness and
must meet worst-case timing bounds.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RT-RB-01 | FIFO order preserved | Order | Push 1–10; pop; assert 1–10 in order |
| TC-RT-RB-02 | `push` on full buffer returns false | Overflow | Fill buffer; `push` one more; assert false |
| TC-RT-RB-03 | `pop` on empty buffer returns false | Underflow | Pop from empty; assert false |
| TC-RT-RB-04 | WCET of `push`/`pop` < 500 ns | Timing | Measure 1 M push/pop cycles; assert P99 < 500 ns |
