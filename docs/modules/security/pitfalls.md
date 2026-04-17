---
title: C++ Pitfalls
icon: material/alert
tags: [Pitfalls, Security]
---

# :warning: Common C++ Pitfalls

| Pitfall | Bug Class | Detection | Safe Alternative |
|---------|----------|-----------|-----------------|
| `BufferOverflow` | Memory corruption | ASan `heap-buffer-overflow` | Bounds-checked write |
| `UseAfterFree` | Memory corruption | ASan `heap-use-after-free` | Set ptr = nullptr |
| `DanglingReference` | UB | ASan `use-after-return` / clang-tidy | Return by value |
| `DataRace` | Concurrency | TSan | `std::mutex` or `std::atomic` |

!!! tip "Mutation Test Pattern"
    Each pitfall module has a **safe version** tested with GoogleTest and an **unsafe version**
    that should be run only under the appropriate sanitizer flag.
    The safe tests must always pass. The unsafe tests demonstrate detection.
