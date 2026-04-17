# SensorFusion — Test Cases

## What is tested
Sensor fusion: weighted average of multiple sensor readings with outlier rejection.

## Why required
Fusion of faulty sensor data without outlier rejection produces wrong state estimates.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RED-SF-01 | Three agreeing sensors → fused value ≈ input | Normal | All sensors = 10.0; assert fused ≈ 10.0 ± 0.01 |
| TC-RED-SF-02 | One outlier sensor rejected | Outlier | Sensors: 10, 10, 100; assert fused ≈ 10 |
| TC-RED-SF-03 | Two faulty sensors → degraded / error | Dual fault | Two outliers; assert DEGRADED or error |
| TC-RED-SF-04 | Fused value weighted by inverse variance | Weighting | Known variances; assert weighted mean correct |
