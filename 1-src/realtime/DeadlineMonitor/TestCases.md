# DeadlineMonitor — Test Cases

## What is tested
Deadline monitor: records task timing and flags missed deadlines.

## Why required
Missed deadlines in real-time systems are safety events; the monitor must
reliably detect every violation.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RT-DM-01 | Task completing before deadline: no violation | Normal | Task time = 80 % of deadline; assert `missed() == false` |
| TC-RT-DM-02 | Task exceeding deadline: violation flagged | Detection | Task time = 110 % of deadline; assert `missed() == true` |
| TC-RT-DM-03 | Miss counter increments per violation | Counter | 3 deadline misses; assert `missCount() == 3` |
| TC-RT-DM-04 | `reset()` clears all counters | Reset | Miss 2, reset; assert `missCount() == 0` |
