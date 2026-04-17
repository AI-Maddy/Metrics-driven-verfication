# RWLock — Test Cases

## What is tested
Reader-writer lock allowing concurrent reads but exclusive writes.

## Why required
Incorrect RW-lock semantics (e.g., writer starvation or concurrent write) are
silent in single-threaded tests but crash in production.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-CON-RW-01 | Multiple concurrent readers do not block each other | Read concurrency | Spawn 8 reader threads; measure overlap with timestamps; all overlap |
| TC-CON-RW-02 | Writer acquires exclusive access (no concurrent readers) | Write exclusivity | Hold write lock; attempt read from another thread; assert blocked |
| TC-CON-RW-03 | No writer starvation under reader flood | Fairness | Continuous reader stream; writer must acquire within 500 ms |
| TC-CON-RW-04 | TSan clean under mixed read/write stress | Race freedom | 4 readers + 2 writers for 5 s; TSan must not report errors |
