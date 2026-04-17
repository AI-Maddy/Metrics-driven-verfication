# WordParser — Test Cases

## What is tested
ARINC 429 word decode: label, SSM, SDI, data field extraction, parity check.

## Why required
Avionics buses carry flight-safety data; incorrect bit-field extraction can cause erroneous displays.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-AVI-WP-01 | Label field (bits 1–8) extracted correctly | Field mapping | Build word with known label 0x20; assert `getLabel() == 0x20` |
| TC-AVI-WP-02 | Odd-parity check passes for valid word | Parity validation | Construct word with correct parity bit; assert `checkParity() == true` |
| TC-AVI-WP-03 | Even-parity word fails parity check | Fault detection | Flip parity bit; assert `checkParity() == false` |
| TC-AVI-WP-04 | BNR data field (bits 11–29) decoded to engineering value | Numerical accuracy | Known BNR word 0x00020000; assert decoded ≈ expected float ± 0.001 |
