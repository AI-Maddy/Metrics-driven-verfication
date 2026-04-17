# Realtime Scheduler — Test Cases

## What is tested
Fixed-priority preemptive scheduler: task registration, period enforcement, deadline tracking.

## Why required
A scheduler that misorders tasks or misses deadlines violates real-time guarantees.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RT-SCH-01 | Higher-priority task preempts lower-priority | Priority order | Register high and low; advance clock; assert high runs first |
| TC-RT-SCH-02 | Periodic task executes at every multiple of its period | Periodicity | Register 10 ms task; advance 100 ms; assert 10 executions |
| TC-RT-SCH-03 | Deadline miss recorded when task overruns | Deadline | Register 1 ms task with 2 ms WCET; assert miss logged |
| TC-RT-SCH-04 | Idle task runs when no other task ready | Idle | No tasks registered; assert idle runs |
