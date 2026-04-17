# FileHandle — Test Cases

## What is tested
RAII file-handle wrapper: open, move semantics, no double-close, no resource leak.

## Why required
Incorrect move semantics silently double-close FDs on reassignment; RAII
correctness is foundational for all I/O modules.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-CORE-FH-01 | Constructor opens file; destructor closes it | RAII lifecycle | Open temp file; let handle go out of scope; assert fd no longer valid |
| TC-CORE-FH-02 | Move constructor transfers ownership; source becomes null | Move semantics | `FileHandle b = std::move(a)`; assert `a.get() == nullptr` |
| TC-CORE-FH-03 | Move assignment closes existing file before taking ownership | No double resource | Assign to pre-opened handle; Valgrind/ASan must show no double-free |
| TC-CORE-FH-04 | Copy constructor and copy assignment are deleted | Non-copyable contract | Static assert that copy is ill-formed (`std::is_copy_constructible` == false) |
| TC-CORE-FH-05 | Open non-existent file throws `std::runtime_error` | Exception safety | Pass invalid path; assert `std::runtime_error` thrown |
