# pImpl — Test Cases

## What is tested
Pointer-to-implementation idiom: ABI stability, compile-time separation, correct lifecycle.

## Why required
A broken pImpl (e.g., missing destructor in .cpp) causes linker errors or leaks;
completeness of the impl must be tested.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-IDM-PI-01 | Object constructed and usable through public API | Basic correctness | Construct; call method; assert expected return value |
| TC-IDM-PI-02 | No memory leak on destruction | RAII | Create and destroy in Valgrind; assert 0 bytes leaked |
| TC-IDM-PI-03 | Move construction transfers impl ownership | Move semantics | `Foo b = std::move(a)`; assert `a.impl == nullptr` |
| TC-IDM-PI-04 | Recompiling Impl does not require recompiling Header | ABI | Change impl internals; only Impl.cpp recompiles (build log check) |
