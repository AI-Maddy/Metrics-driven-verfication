# Adapter — Test Cases

## What is tested
Adapter bridges `Logger` target interface to `LegacyLogger` adaptee.

## Why required
Interface bridging must preserve all message content and parameters; adapter
transparency is required for LSP compliance.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-ADP-01 | `log(msg)` forwards message to `LegacyLogger::writeEntry` | Message delivery | Assert `lastMsg() == "hello"` |
| TC-PAT-ADP-02 | Severity constructor parameter forwarded | Parameter mapping | Construct with severity 3; log; assert `lastSeverity() == 3` |
| TC-PAT-ADP-03 | Used polymorphically through `Logger*` | LSP | Store in `Logger*`; call `log()`; assert legacy received it |
| TC-PAT-ADP-04 | Empty string forwarded without crash | Edge case | `log("")`; assert `lastMsg() == ""` |
