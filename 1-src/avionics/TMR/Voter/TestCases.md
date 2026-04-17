# Voter — Test Cases

## What is tested
Triple Modular Redundancy (TMR) voter: selects majority value from three redundant channels.

## Why required
TMR is a key safety mechanism in avionics; voter logic must be provably correct for DO-178C Level A.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-AVI-TMR-01 | All three channels agree → output equals that value | Normal operation | `vote(10, 10, 10)` → 10 |
| TC-AVI-TMR-02 | One channel deviates → majority of two wins | Single fault | `vote(10, 10, 99)` → 10; fault flag for channel C |
| TC-AVI-TMR-03 | Two channels deviate → minority wins for one, fault reported | Double fault | `vote(10, 99, 99)` → 99; dual-fault flag raised |
| TC-AVI-TMR-04 | All channels disagree (split) → returns error | No majority | `vote(1, 2, 3)` → `ERR_NO_MAJORITY` |
