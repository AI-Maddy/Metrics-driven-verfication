# NonCopyable — Test Cases

## What is tested
CRTP non-copyable base: deleted copy constructor and copy assignment.

## Why required
Accidental copy of resource-owning objects causes double-free; compile-time
enforcement must be verified.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-IDM-NC-01 | Copy construction is ill-formed | Compile-time | `static_assert(!std::is_copy_constructible_v<MyClass>)` |
| TC-IDM-NC-02 | Copy assignment is ill-formed | Compile-time | `static_assert(!std::is_copy_assignable_v<MyClass>)` |
| TC-IDM-NC-03 | Move construction still works if defined | Move allowed | Construct via `std::move`; assert object in valid state |
| TC-IDM-NC-04 | Derived class inherits non-copyable constraint | Inheritance | Subclass of NonCopyable also fails copy static_assert |
