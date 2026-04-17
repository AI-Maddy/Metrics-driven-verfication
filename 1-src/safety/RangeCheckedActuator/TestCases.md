# RangeCheckedActuator — Test Cases

## What is tested
Range-checked actuator command: clamps and rejects out-of-range setpoints.

## Why required
Actuator over-travel causes physical damage; software range enforcement must be
verified at every boundary.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SAF-RA-01 | Setpoint within range: forwarded unchanged | Nominal | Set 50 % (range 0–100 %); assert actuator receives 50 % |
| TC-SAF-RA-02 | Setpoint above max: clamped to max | Upper bound | Set 150 %; assert actuator receives 100 % |
| TC-SAF-RA-03 | Setpoint below min: clamped to min | Lower bound | Set -10 %; assert actuator receives 0 % |
| TC-SAF-RA-04 | Out-of-range event logged / counter incremented | Observability | Exceed range; assert `violationCount() == 1` |
