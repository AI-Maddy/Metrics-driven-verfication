# MotorController StateMachine — Test Cases

## What is tested
State machine transitions: Stopped ↔ Running, any → Fault.

## Why required
Illegal transitions (e.g., Running → Running without fault) indicate missing
guard logic; full transition matrix coverage required.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-HW-SM-01 | Stopped → start() → Running | Valid transition | `mc.start()`; assert `state() == Running` |
| TC-HW-SM-02 | Running → stop() → Stopped | Valid transition | Start then stop; assert `state() == Stopped` |
| TC-HW-SM-03 | Any state → fault() → Fault | Safety override | From Stopped and Running; assert `state() == Fault` always |
| TC-HW-SM-04 | Running → start() → stays Running (no double-start) | Guard check | Start twice; assert state unchanged on second call |
