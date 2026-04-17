# RAIIResource — Test Cases

## What is tested
RAII resource guard: acquisition on construction, release on destruction.

## Why required
Resources not released on exception cause leaks in embedded and server code; exception-safety tests are mandatory.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-MOD-RR-01 | Resource acquired in constructor | Acquisition | Mock resource counter; construct guard; assert count == 1 |
| TC-MOD-RR-02 | Resource released in destructor | Release | Destroy guard; assert count == 0 |
| TC-MOD-RR-03 | Resource released even when exception thrown | Exception safety | Wrap construction in try/catch; throw from user code; assert released |
| TC-MOD-RR-04 | No double-release on move | Move safety | Move guard; destroy source; only one release |
