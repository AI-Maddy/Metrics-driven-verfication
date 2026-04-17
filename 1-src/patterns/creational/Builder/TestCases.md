# Builder — Test Cases

## What is tested
Fluent builder for `NetworkConfig`: mandatory field enforcement, optional defaults, invalid-value rejection.

## Why required
Builder invariants ensure no object is constructed in an invalid state, eliminating
a class of null-dereference and misconfiguration bugs.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-BLD-01 | All fields specified → config contains those values | Full build | Assert each field matches what was set |
| TC-PAT-BLD-02 | Optional fields not set → defaults applied | Defaults | Build with only mandatory fields; assert timeout=5000, TLS=false |
| TC-PAT-BLD-03 | Missing `host` → `build()` throws `std::logic_error` | Mandatory field | Omit host; assert exception |
| TC-PAT-BLD-04 | Missing `port` → `build()` throws `std::logic_error` | Mandatory field | Omit port; assert exception |
| TC-PAT-BLD-05 | Port 0 or >65535 throws `std::invalid_argument` | Range validation | Feed invalid ports; assert exception at setter |
