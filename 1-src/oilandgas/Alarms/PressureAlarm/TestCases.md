# PressureAlarm — Test Cases

## What is tested
Pressure alarm: trip at high setpoint, clear at low setpoint (hysteresis).

## Why required
IEC 61511 SIL-2 requires alarm functions to be tested at every trip boundary.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-OAG-PA-01 | Pressure below trip setpoint → NORMAL | Nominal | Feed 80 bar (trip = 100 bar); assert status == NORMAL |
| TC-OAG-PA-02 | Pressure at trip setpoint → ALARM | Boundary | Feed exactly 100 bar; assert ALARM |
| TC-OAG-PA-03 | Alarm clears only when pressure falls to clear setpoint | Hysteresis | Trip at 100; reduce to 95 (clear = 90); assert still ALARM; reduce to 89; assert NORMAL |
| TC-OAG-PA-04 | Sensor out-of-range → FAULT | Fault handling | Feed -999 bar; assert FAULT not ALARM |
