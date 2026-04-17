# Factory Method — Test Cases

## What is tested
Factory method that creates Product objects by type key without exposing concrete classes.

## Why required
Factory correctness ensures that callers receive the right concrete type and that
unknown types are rejected early.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-FAC-01 | `create("A")` returns non-null ProductA | Product A creation | Assert `name() == "ProductA"` |
| TC-PAT-FAC-02 | `create("B")` returns non-null ProductB | Product B creation | Assert `name() == "ProductB"` |
| TC-PAT-FAC-03 | Unknown type key throws `std::invalid_argument` | Error handling | `create("Z")`; assert exception |
| TC-PAT-FAC-04 | Returned pointer is polymorphic `Product*` | LSP | Store in `unique_ptr<Product>`; virtual dispatch works |
