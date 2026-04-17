# BufferOverflow — Test Cases

## What is tested
Buffer-overflow pitfall demonstration and ASan/safe alternative detection.

## Why required
Buffer overflows are the most exploited vulnerability class; the pitfall module
must reliably trigger ASan to teach the detection method.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PIT-BO-01 | Safe version with bounds check does not overflow | Baseline | Write N bytes to N-byte buffer; assert no error |
| TC-PIT-BO-02 | Safe version rejects write beyond bounds | Guard | Write N+1 bytes; assert error / no overflow |
| TC-PIT-BO-03 | Unsafe version detected by ASan | Tool detection | Run under `-fsanitize=address`; assert ASAN report for overflow |
| TC-PIT-BO-04 | Overflow at index 0 still caught | Zero index | Write to index -1 (UB); ASan must catch heap-buffer-underflow |
