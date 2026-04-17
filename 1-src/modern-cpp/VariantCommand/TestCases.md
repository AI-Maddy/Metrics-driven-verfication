# VariantCommand — Test Cases

## What is tested
Command pattern using `std::variant` for type-safe dispatch without virtual functions.

## Why required
Incorrect `std::visit` visitor (missing alternative, wrong return type) produces
compile errors or silently does nothing.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-MOD-VC-01 | `StartCommand` dispatched and executed | Variant dispatch | Store `StartCommand` in variant; visit; assert start action called |
| TC-MOD-VC-02 | `StopCommand` dispatched and executed | Variant dispatch | Same for StopCommand |
| TC-MOD-VC-03 | All alternatives covered (exhaustive visitor) | Coverage | `std::visit` with overloaded; must compile without `[[fallthrough]]` warning |
| TC-MOD-VC-04 | Correct alternative active after assignment | Type-identity | Assign `StopCommand`; assert `std::holds_alternative<StopCommand>` |
