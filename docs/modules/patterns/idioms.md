---
title: C++ Idioms
icon: material/puzzle
tags: [Patterns]
---

# :puzzle_piece: C++ Idioms

> NonCopyable · pImpl · TypeErasure · ZeroCost

| TC-ID Range | Pattern | Key Tests |
|------------|---------|----------|
| `TC-IDM-NC-01..04` | **NonCopyable** | Copy ctor ill-formed, copy assign ill-formed, move still works, derived inherits |
| `TC-IDM-PI-01..04` | **pImpl** | API correct, no leak, move transfers impl, ABI: only .cpp recompiles |
| `TC-IDM-TE-01..04` | **TypeErasure** | Lambda stored, function pointer, stateful functor, null safe |
| `TC-IDM-ZC-01..04` | **ZeroCost** | Default policy correct, alternate correct, no indirect call in -O2 asm, sizeof == sizeof(int) |
