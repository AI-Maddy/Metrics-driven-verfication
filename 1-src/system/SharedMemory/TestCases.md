# SharedMemory — Test Cases

## What is tested
POSIX shared-memory segment: create, write, read from second process context, unlink.

## Why required
Shared-memory bugs (wrong size, missing unlink) are persistent across runs and
corrupt subsequent tests.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SYS-SHM-01 | Writer writes value; reader reads same value | IPC correctness | Two threads sharing segment; write 42; assert read == 42 |
| TC-SYS-SHM-02 | Segment unlinked after close: not accessible again | Cleanup | Open, close, unlink; assert reopen fails |
| TC-SYS-SHM-03 | Concurrent access without synchronisation detected by TSan | Race check | Two threads write simultaneously; TSan must flag race |
| TC-SYS-SHM-04 | Write + mutex: TSan clean | Fix | Add mutex; TSan must not report error |
