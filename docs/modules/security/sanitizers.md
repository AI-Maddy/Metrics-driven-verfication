---
title: Sanitizers
icon: material/bug
tags: [ASan, TSan, MSan, UBSan]
---

# :bug: Sanitizer Demonstrations

Each module **deliberately triggers** the sanitizer to teach engineers what the tool output looks like.

---

## :material-memory: ASan — HeapOverflow

```bash
g++ -fsanitize=address,undefined -o test Tests.cpp && ./test
```

Expected output:
```
==12345==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x...
WRITE of size 1 at 0x... thread T0
    #0 0x... in HeapOverflow::unsafe() HeapOverflow.h:15
```

---

## :material-water: MSan — UninitializedUse

```bash
clang++ -fsanitize=memory -o test Tests.cpp && ./test
```

Expected: `use-of-uninitialized-value` at the line reading `x`.

---

## :material-thread: TSan — DataRaceAdvanced

```bash
g++ -fsanitize=thread -o test Tests.cpp && ./test
```

Expected: `DATA RACE` on `bool done` — write in thread T1, read in T2.

---

## :material-alert: UBSan — IntegerOverflow

```bash
g++ -fsanitize=undefined -o test Tests.cpp && ./test
```

Expected: `signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'`
