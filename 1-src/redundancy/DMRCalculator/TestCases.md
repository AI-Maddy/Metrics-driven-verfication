# DMRCalculator — Test Cases

## What is tested
Dual Modular Redundancy (DMR) calculator: two channels compute independently; mismatch triggers alert.

## Why required
DMR is a hardware-fault detection mechanism; divergence detection logic must be
exhaustively tested.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RED-DMR-01 | Both channels agree → output returned | Agreement | Channel A = B = 42; assert output == 42 |
| TC-RED-DMR-02 | Channels disagree → DIVERGENCE error | Mismatch | A = 42, B = 43; assert `ERR_DIVERGENCE` |
| TC-RED-DMR-03 | Injecting fault into channel A detected | Fault injection | Force A to return wrong value; assert error |
| TC-RED-DMR-04 | Mismatch counter increments per divergence | Observability | 3 divergences; assert counter == 3 |
