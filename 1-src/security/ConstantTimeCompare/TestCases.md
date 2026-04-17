# ConstantTimeCompare — Test Cases

## What is tested
Constant-time string comparison that avoids timing side-channels.

## Why required
Variable-time comparison leaks secret length through timing measurements, enabling
timing-oracle attacks.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SEC-CTC-01 | Equal strings return true | Correctness | `compare("abc", "abc")` → true |
| TC-SEC-CTC-02 | Different strings return false | Correctness | `compare("abc", "abd")` → false |
| TC-SEC-CTC-03 | Execution time does not vary with mismatch position | Constant time | Time 10 000 comparisons with mismatch at pos 0 vs pos N-1; assert stddev < 2 % |
| TC-SEC-CTC-04 | Empty strings handled without crash | Edge case | `compare("", "")` → true; no UB |
