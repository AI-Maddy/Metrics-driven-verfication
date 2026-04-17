---
title: C++ Verification
icon: material/language-cpp
tags: [C++, Verification]
---

# :material-language-cpp: C++ Verification

---

## :package: Module Categories

=== "General C++"
    | Category | Key Obligations |
    |----------|----------------|
    | OOP / Inheritance | LSP, polymorphic dispatch, constructor invariants |
    | RAII / Resource Management | No leak on exception, no double-free, move semantics |
    | Design Patterns (GoF) | Each pattern tested through its intent, not implementation |
    | Modern C++ (C++17/20) | `std::variant`, `std::optional`, ranges, execution policies |
    | Idioms | pImpl ABI stability, type erasure callable types, zero-overhead proof |

=== "Embedded C++"
    | Category | Key Obligations |
    |----------|----------------|
    | HAL / Register access | Bit-level correctness, `volatile` qualification proof |
    | ISR | `noexcept`, no heap allocation, WCET bound |
    | State machines | Full transition matrix, entry/exit actions |
    | Active Object | FIFO order, graceful shutdown, queue overflow |
    | Real-time | Deadline miss detection, jitter P99, watchdog expiry |

=== "System C++"
    | Category | Key Obligations |
    |----------|----------------|
    | POSIX I/O | RAII fd, no leak, move semantics |
    | Threads | TSan clean, deadlock-free, mutex ordering |
    | Lock-free | FIFO order, no ABA, TSan clean |
    | Shared memory | Correct IPC, synchronisation, unlink on close |
    | AMP/SMP | Acquire-release ordering, NUMA locality, no false sharing |

---

## :zap: C++ Pitfalls Covered

!!! danger "The Big Four C++ Memory Bugs"
    | Pitfall | Detection | Module |
    |---------|-----------|--------|
    | Buffer Overflow | ASan `heap-buffer-overflow` | `pitfalls/BufferOverflow` |
    | Use-After-Free | ASan `heap-use-after-free` | `pitfalls/UseAfterFree` |
    | Dangling Reference | ASan `use-after-return` / clang-tidy | `pitfalls/DanglingReference` |
    | Data Race | TSan | `pitfalls/DataRace` |

!!! warning "Integer and Undefined Behaviour"
    | Bug | Detection | Module |
    |-----|-----------|--------|
    | Signed integer overflow | UBSan `signed-integer-overflow` | `sanitizers/UBSan/IntegerOverflow` |
    | Uninitialised use | MSan `use-of-uninitialized-value` | `sanitizers/MSan/UninitializedUse` |
    | Advanced data race | TSan (relaxed atomics) | `sanitizers/TSan/DataRaceAdvanced` |
    | Heap overflow | ASan | `sanitizers/ASan/HeapOverflow` |
