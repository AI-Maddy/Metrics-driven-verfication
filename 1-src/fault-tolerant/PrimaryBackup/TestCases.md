# PrimaryBackup — Test Cases

## What is tested
Primary-backup failover: route to primary; on exception fall back to backup.

## Why required
Incorrect exception handling (swallowing errors, wrong fallback) creates silent
incorrect results in safety-critical paths.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-FT-PB-01 | Primary healthy → result from primary | Normal path | Mock primary returning 42; assert output == 42 |
| TC-FT-PB-02 | Primary throws → fallback to backup | Failover | Mock primary throwing; assert output == backup result |
| TC-FT-PB-03 | Both fail → exception propagated to caller | Total failure | Both mocks throw; assert `std::exception` propagates |
| TC-FT-PB-04 | Failover counter increments on each primary failure | Observability | Three primary failures; assert counter == 3 |
