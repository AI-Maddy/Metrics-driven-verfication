# Decorator — Test Cases

## What is tested
Transparent text-processing decorators: UpperCase and Trim, individually and stacked.

## Why required
Decorator stacking must be commutative where order doesn't matter and correct
where order does; each combination must be independently tested.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-DEC-01 | Plain processor returns input unchanged | Base component | `process("hello")` → "hello" |
| TC-PAT-DEC-02 | UpperCaseDecorator uppercases all characters | Single decorator | `process("hello world")` → "HELLO WORLD" |
| TC-PAT-DEC-03 | TrimDecorator removes leading/trailing whitespace | Single decorator | `process("  hi  ")` → "hi" |
| TC-PAT-DEC-04 | Stacked Trim + UpperCase: both effects applied | Decorator stack | `process("  hello  ")` → "HELLO" |
