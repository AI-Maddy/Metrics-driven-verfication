# MMapFile — Test Cases

## What is tested
Memory-mapped file: map, read, write, unmap correctly.

## Why required
Incorrect `munmap` or size mismatch causes SIGSEGV or silent data corruption.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-SYS-MM-01 | Map file and read expected content | Basic read | Write known content; mmap; assert byte-for-byte match |
| TC-SYS-MM-02 | Write to map and unmmap persists to file | Write-back | Modify mapped region; unmap; re-open file; assert modified |
| TC-SYS-MM-03 | Unmap releases memory (no leak) | Resource release | Valgrind: assert no memory leak after unmap |
| TC-SYS-MM-04 | Map beyond file size → error or zero-extends | OOB safety | Map 2 × file size; assert no crash; out-of-file region reads 0 |
