# KSpaceFilter — Test Cases

## What is tested
K-space low-pass filter applied to MRI raw data before reconstruction.

## Why required
Incorrect filter cutoff degrades SNR or introduces Gibbs ringing; numerical
accuracy tests are required per IEC 62304.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-MED-KSF-01 | DC component (k=0) passes unchanged | Pass-band | Input: single DC spike; assert output spike ≈ input ± 1e-6 |
| TC-MED-KSF-02 | High-frequency component above cutoff is attenuated ≥ 40 dB | Stop-band | Input: Nyquist-frequency tone; assert output power / input < 1e-4 |
| TC-MED-KSF-03 | Filter is linear: `filter(a+b) == filter(a) + filter(b)` | Linearity | Random a, b; compare outputs; assert element-wise difference < 1e-5 |
| TC-MED-KSF-04 | Output size matches input size | Shape contract | Verify `output.size() == input.size()` for various lengths |
