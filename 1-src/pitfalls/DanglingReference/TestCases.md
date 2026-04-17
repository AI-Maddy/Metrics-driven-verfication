# DanglingReference — Test Cases

## What is tested
Dangling-reference pitfall: reference to destroyed local returned from function.

## Why required
Dangling references produce undefined behaviour that UBSan or ASan must detect
for teaching purposes.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PIT-DR-01 | Safe reference: valid local lifetime | Baseline | Return value not reference; assert correct result |
| TC-PIT-DR-02 | Dangling reference caught by ASan use-after-return | ASan | Enable `-fsanitize=address -fsanitize-address-use-after-return`; trigger dangling |
| TC-PIT-DR-03 | `std::string_view` of temporary triggers warning | Compiler | `-Wall`; assign view to rvalue string; assert warning |
| TC-PIT-DR-04 | `lifetime` static analysis detects pitfall | Static analysis | Run `clang-tidy` with `cppcoreguidelines`; assert diagnostic |
