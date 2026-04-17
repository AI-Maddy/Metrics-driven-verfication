# Command Pattern — Test Cases

## What is tested
Command pattern: encapsulate request as object with `execute()` and `undo()`.

## Why required
Undo stack correctness requires that each command reverses exactly its own effect.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-CMD-01 | `execute()` performs the intended action | Forward action | Execute IncrementCommand; assert counter == 1 |
| TC-PAT-CMD-02 | `undo()` reverses the action exactly | Undo | Execute then undo; assert counter == 0 |
| TC-PAT-CMD-03 | Sequence of N commands then N undos restores original state | Stack order | 3 commands then 3 undos; assert original state |
| TC-PAT-CMD-04 | `undo()` on never-executed command is safe | Safety | Call `undo()` before `execute()`; no crash or UB |
