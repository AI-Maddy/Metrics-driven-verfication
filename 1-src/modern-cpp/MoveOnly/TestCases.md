# MoveOnly — Test Cases

## What is tested
Move-only type: move construction, move assignment, correct deleted copy.

## Why required
Move-only types model unique ownership; a copy that compiles but copies a resource handle is a bug.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-MOD-MO-01 | Move construction transfers resource; source is empty | Ownership transfer | `MoveOnly b = std::move(a)`; assert `a.empty()` and `b.valid()` |
| TC-MOD-MO-02 | Move assignment transfers resource from rhs to lhs | Assignment | `b = std::move(a)`; assert same conditions |
| TC-MOD-MO-03 | Copy construction is deleted | Compile-time | `static_assert(!std::is_copy_constructible_v<MoveOnly>)` |
| TC-MOD-MO-04 | Destructor releases resource exactly once | No double-free | ASan run; destroy two moved-from objects; no error |
