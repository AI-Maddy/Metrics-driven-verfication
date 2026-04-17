# RedundantComm — Test Cases

## What is tested
Redundant communication: primary and backup channel with automatic failover.

## Why required
Communication redundancy is required in avionics and automotive safety architectures;
failover correctness must be tested.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RED-RC-01 | Message delivered via primary when healthy | Normal path | Mock healthy primary; assert delivered == primary output |
| TC-RED-RC-02 | Primary failure → switch to backup | Failover | Fail primary; assert message delivered via backup |
| TC-RED-RC-03 | Both channels fail → delivery failure reported | Total loss | Fail both; assert delivery failure |
| TC-RED-RC-04 | Primary recovery restores primary path | Recovery | Fail primary, recover; assert back to primary |
