# EnvelopeDetector — Test Cases

## What is tested
Envelope detector (Hilbert-transform magnitude) for ultrasound A-mode lines.

## Why required
Incorrect envelope distorts B-mode images and produces false tissue boundaries.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-MED-ED-01 | Envelope of a pure tone equals constant amplitude | Analytical check | 1 MHz tone; assert envelope ≈ amplitude ± 2 % |
| TC-MED-ED-02 | Envelope of zero signal is zero | Zero input | All-zero input; assert all output == 0.0 |
| TC-MED-ED-03 | Peak of envelope aligns with peak of signal | Timing | Gaussian-modulated pulse; assert envelope peak sample matches signal peak |
| TC-MED-ED-04 | Output non-negative for any real input | Physical constraint | Random ±1 signal; assert all `detect(x) >= 0.0` |
