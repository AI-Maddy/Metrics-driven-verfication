# Shape Hierarchy — Test Cases

## What is tested
LSP, polymorphic dispatch, constructor invariants for Shape / Rectangle hierarchy.

## Why required
OOP correctness — polymorphic area dispatch and constructor guards — must be
exercised via both static and dynamic binding.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-OOP-SH-01 | `Rectangle(3, 4).area() == 12` | Basic computation | Direct call; assert == 12.0 |
| TC-OOP-SH-02 | Polymorphic dispatch via `Shape*` returns same result | LSP | `Shape* s = new Rectangle(3, 4)`; assert `s->area() == 12.0` |
| TC-OOP-SH-03 | Non-positive dimension throws `std::invalid_argument` | Invariant | `Rectangle(0, 5)` and `Rectangle(-1, 5)`; assert exception |
| TC-OOP-SH-04 | Mutation: remove dimension check → tests fail | Mutation testing | Remove `if (w <= 0…)` guard; TC-03 must fail |
