# TypeErasure — Test Cases

## What is tested
Type-erasure wrapper (similar to `std::function`): stores and calls heterogeneous callables.

## Why required
Type-erasure implementations are error-prone (virtual dispatch, small-buffer
optimisation); correctness must cover all callable categories.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-IDM-TE-01 | Lambda stored and invoked correctly | Function call | Store `[](int x){return x*2;}`; call with 5; assert 10 |
| TC-IDM-TE-02 | Function pointer stored and invoked | Callable variety | Store plain function pointer; call and verify result |
| TC-IDM-TE-03 | Functor object stored and invoked | Stateful callable | Store stateful functor; verify state update after call |
| TC-IDM-TE-04 | Null wrapper invocation throws or returns default | Safety | Default-constructed wrapper; assert safe call behaviour |
