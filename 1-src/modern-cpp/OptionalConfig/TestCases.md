# OptionalConfig — Test Cases

## What is tested
Optional-valued configuration holder; safe access with `value_or` and `has_value`.

## Why required
Dereferencing an empty `std::optional` is UB; all access paths must be tested.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-MOD-OC-01 | `has_value()` false after default construction | Empty state | Default-construct; assert `has_value() == false` |
| TC-MOD-OC-02 | `has_value()` true after assignment | Populated state | Assign value; assert `has_value() == true` |
| TC-MOD-OC-03 | `value_or(default)` returns default when empty | Safe access | Empty optional; `value_or(99)` returns 99 |
| TC-MOD-OC-04 | `reset()` clears value; `has_value()` returns false | Reset | Set, reset; assert empty |
