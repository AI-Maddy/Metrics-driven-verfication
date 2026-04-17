# JitterMeasurement — Test Cases

## What is tested
Jitter measurement: captures timing variation of periodic task and computes statistics.

## Why required
Jitter above specification triggers real-time violations; the measurement
module must accurately report max and stddev jitter.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RT-JM-01 | Perfect-period task reports 0 jitter | Zero jitter | Feed exactly periodic timestamps; assert `maxJitter() == 0` |
| TC-RT-JM-02 | Known ±100 µs jitter reported correctly | Accuracy | Feed timestamps with ±100 µs variation; assert max ≈ 100 µs ± 5 µs |
| TC-RT-JM-03 | `percentile(99)` returns correct P99 latency | Statistics | Feed 1000 samples; assert P99 value matches numpy reference |
| TC-RT-JM-04 | Jitter spike above limit triggers alert | Alarm | Feed one 500 µs spike; assert `violationCount() == 1` |
