# LaneDeparture — Test Cases

## What is tested
Lane-departure detection algorithm that classifies lateral offset as safe / warning / critical.

## Why required
ISO 26262 ASIL-B requires MC/DC coverage of every safety decision in a lane-keeping system.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-AUT-LD-01 | Lateral offset within ±0.3 m → SAFE | Normal operation | Feed calibrated offset 0.0, ±0.2, ±0.3 m; assert status == SAFE |
| TC-AUT-LD-02 | Offset 0.3–0.5 m → WARNING | Alert threshold | Sweep 0.31, 0.4, 0.50 m; assert status == WARNING |
| TC-AUT-LD-03 | Offset > 0.5 m → CRITICAL | Safety boundary | Feed 0.51, 0.8, 1.0 m; assert status == CRITICAL |
| TC-AUT-LD-04 | Invalid sensor input (NaN/INF) → INVALID | Fault robustness | Pass `std::numeric_limits<float>::quiet_NaN()`; assert INVALID |
| TC-AUT-LD-05 | MC/DC for compound condition `(offset > warn) && (speed > 20)` | ASIL-B MC/DC | Enumerate all 4 independent influence combinations |
