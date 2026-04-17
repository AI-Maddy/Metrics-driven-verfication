# TMRVoter — Test Cases

## What is tested
Triple Modular Redundancy voter: majority-vote algorithm.

## Why required
Equivalent to Voter in avionics/TMR; verified separately for general redundancy use.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RED-TMR-01 | All three agree → output that value | Agreement | `vote(5, 5, 5)` → 5 |
| TC-RED-TMR-02 | One disagrees → majority output, fault flag for minority | Single fault | `vote(5, 5, 9)` → 5, fault on channel C |
| TC-RED-TMR-03 | Two disagree → minority wins for pair, dual-fault flag | Double fault | `vote(5, 9, 9)` → 9, dual fault |
| TC-RED-TMR-04 | All three different → NO_MAJORITY error | No consensus | `vote(1, 2, 3)` → `ERR_NO_MAJORITY` |
