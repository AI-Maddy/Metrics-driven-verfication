# DifferentialDrive — Test Cases

## What is tested
Differential-drive kinematics: wheel velocities → linear/angular velocity and odometry.

## Why required
Incorrect kinematic model produces wrong odometry, causing navigation failure.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-ROB-DD-01 | Equal wheel speeds → straight-line motion (ω = 0) | Straight drive | `vL = vR = 1 m/s`; assert `omega() ≈ 0` |
| TC-ROB-DD-02 | Opposite wheel speeds → rotation about centre | Pivot | `vL = -vR`; assert `v_linear ≈ 0`, `omega ≠ 0` |
| TC-ROB-DD-03 | Odometry after 1 m straight drive: pose x ≈ 1.0 | Integration | Integrate for 1 s at 1 m/s; assert `x ≈ 1.0 ± 0.01` |
| TC-ROB-DD-04 | 90° turn: heading changes by π/2 | Turn accuracy | Pivot 90°; assert heading ≈ π/2 ± 0.01 |
