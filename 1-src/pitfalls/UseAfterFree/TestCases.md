# UseAfterFree — Test Cases

## What is tested
Use-after-free pitfall: access through pointer after `delete`.

## Why required
UAF is the top memory-safety bug class; ASan must reliably detect it for the
training module to be effective.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PIT-UAF-01 | Normal allocation and use before free: correct | Baseline | Allocate, use, free; assert correct value read |
| TC-PIT-UAF-02 | Access after free: ASan reports heap-use-after-free | ASan detection | Allocate, free, read; run under ASan; assert error |
| TC-PIT-UAF-03 | Dangling pointer set to nullptr prevents re-use | Safe practice | Set ptr = nullptr; dereference null; crash on nullptr not UAF |
| TC-PIT-UAF-04 | Valgrind `--tool=memcheck` reports invalid read | Tool coverage | Same scenario under Valgrind; assert "Invalid read" message |
