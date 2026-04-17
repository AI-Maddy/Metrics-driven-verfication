# ASan HeapOverflow — Test Cases

## What is tested
Heap buffer overflow pitfall and ASan detection.

## Why required
The training module must reliably trigger ASan's `heap-buffer-overflow` report
so students learn the tool output.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SAN-AH-01 | Safe in-bounds write: no ASan error | Baseline | Write to valid index; run under ASan; assert no report |
| TC-SAN-AH-02 | One-byte over-write: ASan reports heap-buffer-overflow | Overflow | Write to `ptr[N]` (allocated N); run under ASan; assert error |
| TC-SAN-AH-03 | Error report contains correct allocation site | Diagnostics | Assert ASan output includes source location of `new[]` |
| TC-SAN-AH-04 | Valgrind `memcheck` also detects the overflow | Tool coverage | Same binary without ASan; run Valgrind; assert "Invalid write" |
