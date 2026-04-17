# Strategy Pattern — Test Cases

## What is tested
Strategy pattern: swap algorithms at runtime through a common interface.

## Why required
Swapping strategies must not break the context's invariants; each strategy's
contract must be independently verified.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-STR-01 | StrategyA produces expected result | Algorithm A | Set strategy A; call `execute()`; assert known output |
| TC-PAT-STR-02 | StrategyB produces expected result | Algorithm B | Set strategy B; same input; assert different known output |
| TC-PAT-STR-03 | Switching strategy mid-use works correctly | Runtime switch | Set A, compute; set B, compute; assert B's result |
| TC-PAT-STR-04 | Null/nullptr strategy throws or uses default | Safety | Set nullptr; call execute; assert defined behaviour |
