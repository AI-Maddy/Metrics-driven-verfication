# FileDescriptor — Test Cases

## What is tested
RAII file-descriptor wrapper: open, read, write, close, no leak on exception.

## Why required
Leaked file descriptors exhaust OS limits; RAII correctness must be verified
with explicit destructor and exception-path tests.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SYS-FD-01 | Constructor opens fd; destructor closes it | Lifecycle | Open temp file; let RAII go out of scope; assert fd invalid |
| TC-SYS-FD-02 | Move constructor transfers ownership | Move semantics | `FD b = std::move(a)`; assert `a.get() == -1` |
| TC-SYS-FD-03 | No fd leak when exception thrown after open | Exception safety | Throw after open; ASan / strace confirm fd closed |
| TC-SYS-FD-04 | Write then read returns same data | I/O roundtrip | Write "hello"; seek 0; read; assert "hello" |
