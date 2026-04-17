# SafetyInterlock — Test Cases

## What is tested
Safety interlock: prevents hazardous actuator command unless all preconditions are satisfied.

## Why required
IEC 61508 SIL-3: each interlock condition must be independently tested to ensure
no condition can be bypassed.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RT-SI-01 | All preconditions met → command permitted | Nominal | Set all conditions true; assert `permit() == true` |
| TC-RT-SI-02 | Any single condition false → command blocked | Single fault | Negate each condition one at a time; assert `permit() == false` |
| TC-RT-SI-03 | MC/DC coverage of combined condition expression | ASIL | Enumerate all independent condition combinations |
| TC-RT-SI-04 | Interlock cannot be bypassed via API | Security | Call bypass API; assert not possible or returns error |
