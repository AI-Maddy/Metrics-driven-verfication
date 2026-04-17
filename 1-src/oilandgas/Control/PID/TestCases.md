# PID Controller — Test Cases

## What is tested
Discrete PID controller: proportional, integral, derivative contributions and output clamping.

## Why required
Incorrect integrator windup or derivative kick can destabilise a process control loop.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-OAG-PID-01 | Zero error → zero output (steady state) | Baseline | Set setpoint = process; assert `compute() == 0.0` |
| TC-OAG-PID-02 | Positive error → positive proportional term | P-term sign | Error = 10; Kp = 2; assert output ≈ 20 |
| TC-OAG-PID-03 | Persistent error accumulates in integrator | I-term | Constant error over 10 steps; assert output grows |
| TC-OAG-PID-04 | Output clamped to [min, max] range | Windup protection | Drive output far past max; assert `compute() <= max` |
