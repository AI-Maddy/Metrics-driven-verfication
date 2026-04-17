# RetryBackoff — Test Cases

## What is tested
Exponential back-off retry: retries up to N times with doubling delay.

## Why required
Incorrect retry counts cause either too-aggressive hammering or premature
failure; the delay schedule must be verified.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-FT-RB-01 | Success on first attempt: no retry | Short-circuit | Mock always succeeds; assert invocation count == 1 |
| TC-FT-RB-02 | Success on 3rd attempt after 2 failures | Retry path | Fail twice then succeed; assert invocations == 3 |
| TC-FT-RB-03 | Max retries exceeded → throws after N+1 calls | Exhaustion | Always fail; assert exception and invocations == N+1 |
| TC-FT-RB-04 | Back-off delays double each retry | Delay schedule | Mock clock; assert delay[i+1] ≈ 2 × delay[i] |
