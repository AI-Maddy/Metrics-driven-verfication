# UBSan IntegerOverflow — Test Cases

## What is tested
Signed integer overflow pitfall and UBSan detection.

## Why required
Signed integer overflow is undefined behaviour in C++; UBSan must reliably detect it.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SAN-UB-01 | Within-range addition: UBSan clean | Baseline | `INT_MAX - 1 + 1`; assert result == INT_MAX, no error |
| TC-SAN-UB-02 | `INT_MAX + 1`: UBSan reports signed-integer-overflow | Detection | `int x = INT_MAX; x + 1`; run under `-fsanitize=undefined`; assert error |
| TC-SAN-UB-03 | Unsigned overflow wraps silently (defined) | UB vs defined | `UINT_MAX + 1 == 0`; UBSan must NOT report this |
| TC-SAN-UB-04 | Error report identifies overflow expression and value | Diagnostics | Assert UBSan output contains file:line and operand values |
