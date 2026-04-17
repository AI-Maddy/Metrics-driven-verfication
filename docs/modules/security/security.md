---
title: Security Modules
icon: material/shield-lock
tags: [Security, Fuzz]
---

# :lock: Security Modules

| Module | Key Technique | Critical Test |
|--------|--------------|--------------|
| `ConstantTimeCompare` | Timing analysis | Execution time stddev < 2% across mismatch positions |
| `InputSanitizer` | Boundary + fuzz | 10K random strings, size boundaries 0/32/33 |
| `SecureConfig` | Schema validation | Unknown key rejected, secret not in log |
| `SecurePacketParser` | Length + null-byte | Length > buffer rejected, fuzz 10K packets |

!!! danger "Timing Side-Channel"
    `ConstantTimeCompare` must pass a timing oracle test — compare execution time for mismatch at position 0 vs position N-1. The difference must be < 2% across 10,000 samples.
