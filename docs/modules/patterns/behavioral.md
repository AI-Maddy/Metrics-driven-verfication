---
title: Behavioral Patterns
icon: material/puzzle
tags: [Patterns]
---

# :puzzle_piece: Behavioral Patterns

> Command · Observer · State · Strategy

| TC-ID Range | Pattern | Key Tests |
|------------|---------|----------|
| `TC-PAT-CMD-01..04` | **Command** | execute(), undo(), N-deep stack, undo-before-execute safe |
| `TC-PAT-OBS-01..04` | **Observer** | Single notify, multi-notify, deregister, weak_ptr safety |
| `TC-PAT-ST-01..04` | **State** | Idle→Active, Active→Idle, entry action, all events no crash |
| `TC-PAT-STR-01..04` | **Strategy** | Strategy A result, Strategy B result, runtime switch, null safe |
| `TC-PAT-COMP-01..04` | **Compression Strategy** | Zip prefix, Gzip differs, empty input, mutation |
