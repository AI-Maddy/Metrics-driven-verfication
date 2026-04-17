# ZeroCost — Test Cases

## What is tested
Zero-cost abstraction: compile-time policy-based configuration with no runtime overhead.

## Why required
A policy abstraction that adds runtime overhead defeats its purpose; assembly
inspection tests verify no-cost guarantee.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-IDM-ZC-01 | Correct result with default policy | Functional | Call with `DefaultPolicy`; assert output matches manual calculation |
| TC-IDM-ZC-02 | Correct result with alternate policy | Policy switch | Call with `FastPolicy`; assert output correct |
| TC-IDM-ZC-03 | No virtual dispatch in generated code | Zero-overhead | Inspect `-O2` assembly; assert no indirect call instruction |
| TC-IDM-ZC-04 | sizeof wrapper == sizeof(int) (no overhead) | Layout | `static_assert(sizeof(Wrapper) == sizeof(int))` |
