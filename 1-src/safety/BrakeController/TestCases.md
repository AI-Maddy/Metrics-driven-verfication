# BrakeController — Test Cases

## What is tested
Safety-critical brake controller: apply brake on fault, never release unless explicitly safe.

## Why required
ISO 26262 ASIL-D: brake controller safe-state (brakes on) must be the
default on any fault; complete condition coverage required.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SAF-BC-01 | Normal operation: brake command tracks driver input | Nominal | Input 50 % brake; assert `output() ≈ 50 %` |
| TC-SAF-BC-02 | Sensor fault → full brake applied immediately | Fail-safe | Inject sensor fault; assert `output() == 100 %` |
| TC-SAF-BC-03 | Brake released only when fault cleared and safe confirmed | Safe-state | Recover fault; assert requires explicit safe confirmation |
| TC-SAF-BC-04 | MC/DC coverage of fault-condition expression | ASIL-D | Enumerate all independent sensor-fault conditions |
