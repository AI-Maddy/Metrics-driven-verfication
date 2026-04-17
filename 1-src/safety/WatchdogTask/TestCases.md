# WatchdogTask — Test Cases

## What is tested
Software watchdog task: monitors peer task liveness and triggers safe-state on timeout.

## Why required
A watchdog that never triggers (or triggers too late) fails its safety function.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SAF-WT-01 | Regular heartbeat: watchdog does not trigger | Normal | Kick every 50 ms (timeout 100 ms); advance 1 s; assert no trigger |
| TC-SAF-WT-02 | Missed heartbeat: watchdog fires within one timeout period | Expiry | Stop kicking; advance 110 ms; assert `triggered() == true` |
| TC-SAF-WT-03 | Safe-state callback invoked on trigger | Callback | Register mock; trigger; assert called exactly once |
| TC-SAF-WT-04 | Multiple timeouts without reset: single safe-state entry | Idempotence | Two expiries without reset; callback called exactly once |
