# SpeedFilter — Test Cases

## What is tested
Low-pass filter on wheel-speed sensor input; rejects spikes and smooths noise.

## Why required
Unfiltered speed spikes trigger false ABS activation; filter correctness is safety-relevant.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-AUT-SF-01 | Steady-state signal passes through with < 2 % error | Gain accuracy | Feed constant 60 km/h for 100 samples; assert output within ±1.2 km/h |
| TC-AUT-SF-02 | Step spike (100→200 km/h for 1 sample) is attenuated | Spike rejection | Feed spike; assert peak output < 70 km/h |
| TC-AUT-SF-03 | Filter output converges within 5 samples after step change | Transient response | Apply step; count samples to reach 95 % of new value; assert ≤ 5 |
| TC-AUT-SF-04 | Invalid (negative) speed clamped to 0 | Input validation | Feed -10.0; assert output >= 0.0 |
