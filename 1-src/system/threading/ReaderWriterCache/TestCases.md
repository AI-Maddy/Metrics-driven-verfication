# ReaderWriterCache — Test Cases

## What is tested
Read-heavy cache protected by reader-writer lock: concurrent reads, exclusive writes.

## Why required
Incorrect RW-lock usage allows concurrent write and read, silently corrupting
the cache.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SYS-RWC-01 | Read returns value written in previous write | Correctness | Write key "x" = 42; multiple readers assert 42 |
| TC-SYS-RWC-02 | Concurrent reads do not block each other | Concurrency | 8 reader threads; time overlap; assert all run in parallel |
| TC-SYS-RWC-03 | Write during reads blocks until readers release | Exclusivity | Hold read locks; writer blocked; release; writer proceeds |
| TC-SYS-RWC-04 | TSan clean under mixed read/write stress | Race freedom | 4 readers + 2 writers, 5 s; TSan clean |
