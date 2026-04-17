# ComplementaryFilter — Test Cases

## What is tested
Complementary filter: fuse gyroscope rate and accelerometer angle estimate.

## Why required
Incorrect filter weights cause drift or noise in angle estimation, degrading robot stability.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-ROB-CF-01 | Static platform (zero rate): angle converges to accelerometer | Convergence | Rate = 0; feed accel at 30°; assert angle → 30° within 1 s |
| TC-ROB-CF-02 | Fast rotation (accel unreliable): filter trusts gyro | Gyro trust | High rate, noisy accel; assert output tracks gyro integral |
| TC-ROB-CF-03 | Filter weights sum to 1.0 | Normalisation | `static_assert(alpha + (1 - alpha) == 1.0)` or runtime |
| TC-ROB-CF-04 | No drift in long-duration static test | Drift check | Static for 60 s sim; assert `abs(angle - true) < 0.1°` |
