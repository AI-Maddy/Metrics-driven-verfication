# FlowCounter — Test Cases

## What is tested
Pulse-counting flow meter: pulse-to-volume conversion and totaliser.

## Why required
Incorrect pulse scaling produces wrong billable volume in custody-transfer
applications (fiscal metering).

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-OAG-FC-01 | N pulses × K factor = expected volume | Conversion | 1000 pulses × 0.001 m³/pulse; assert total == 1.0 m³ |
| TC-OAG-FC-02 | `reset()` zeroes totaliser | Reset | Accumulate then reset; assert `totalVolume() == 0.0` |
| TC-OAG-FC-03 | Flow rate computed correctly from pulse frequency | Rate | 100 pulses in 1 s × factor; assert `flowRate()` matches |
| TC-OAG-FC-04 | Negative pulse count rejected | Validation | Feed -5 pulses; assert error or ignored |
