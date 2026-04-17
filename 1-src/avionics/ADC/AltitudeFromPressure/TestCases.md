# AltitudeFromPressure — Test Cases

## What is tested
Barometric altitude computation from raw ADC pressure reading using ISA formula.

## Why required
DO-178C Level B requires traceability from requirement to test for every altitude output value.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-AVI-AFP-01 | Sea-level pressure (101325 Pa) → 0 m altitude | Baseline | Assert `altitude(101325.0f) ≈ 0.0 ± 1 m` |
| TC-AVI-AFP-02 | 89876 Pa → ~1000 m | Known ISA point | Assert within ± 5 m of 1000 m reference |
| TC-AVI-AFP-03 | Pressure below MIN_VALID → return ERROR_RANGE | OOB handling | Feed 0 Pa and negative; assert error code returned |
| TC-AVI-AFP-04 | Monotonicity: decreasing pressure → increasing altitude | Physical constraint | Sweep 101325→50000 Pa; assert altitude strictly increases |
