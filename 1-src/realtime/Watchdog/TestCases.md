# Watchdog — Test Cases

## What is tested
Hardware watchdog simulation: kick/reset cycle and expiry-triggered system reset.

## Why required
A watchdog that never expires (or expires at wrong timeout) does not fulfil its
safety function; expiry must be tested under fault injection.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RT-WD-01 | Regular kicks prevent expiry | Normal | Kick every 50 ms (timeout = 100 ms); assert no reset after 1 s |
| TC-RT-WD-02 | Missed kick beyond timeout triggers reset | Expiry | Stop kicking; advance clock past timeout; assert `reset()` called |
| TC-RT-WD-03 | Reset callback invoked exactly once per expiry | Single trigger | One expiry; assert callback count == 1 |
| TC-RT-WD-04 | Early kick does not reset timeout timer | Timing | Kick at 10 ms and 90 ms (timeout 100 ms); assert no reset at 100 ms |
