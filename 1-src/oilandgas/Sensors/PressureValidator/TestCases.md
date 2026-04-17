# PressureValidator — Test Cases

## What is tested
Pressure sensor validator: range check, stuck-sensor detection, rate-of-change limit.

## Why required
IEC 61511 requires sensor-validation logic to be independently tested.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-OAG-PV-01 | Reading within valid range → VALID | Nominal | Feed 50 bar (range 0–200 bar); assert VALID |
| TC-OAG-PV-02 | Reading below min or above max → OUT_OF_RANGE | Bounds check | Feed -1 bar and 201 bar; assert OUT_OF_RANGE |
| TC-OAG-PV-03 | Same reading for N consecutive samples → STUCK | Stuck detection | Feed 50 bar × 10 times; assert STUCK |
| TC-OAG-PV-04 | Rate-of-change > limit → SPIKE | Spike detection | Step 50→150 bar in one sample; assert SPIKE |
