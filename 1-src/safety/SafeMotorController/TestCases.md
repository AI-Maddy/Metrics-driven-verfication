# SafeMotorController — Test Cases

## What is tested
Motor controller with safe-state guarantee: Stopped state on any unhandled fault.

## Why required
IEC 61508 requires that a safety function reaches its safe state within the
specified safe-state transition time.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SAF-SMC-01 | Normal start/stop transitions | Baseline | Start then stop; assert state sequence Stopped→Running→Stopped |
| TC-SAF-SMC-02 | Fault → immediate Stopped state | Fail-safe | Inject fault from any state; assert Stopped within 1 ms |
| TC-SAF-SMC-03 | Cannot restart from Fault without explicit reset | Safe-state hold | In Fault; call start(); assert still Fault |
| TC-SAF-SMC-04 | `reset()` from Fault → Stopped (not Running) | Reset target | Reset; assert Stopped not Running |
