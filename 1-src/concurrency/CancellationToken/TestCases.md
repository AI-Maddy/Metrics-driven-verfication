# CancellationToken — Test Cases

## What is tested
Cooperative cancellation token: signal and check cancellation across threads.

## Why required
Leaked threads from missed cancellation waste resources and cause hangs in production.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-CON-CT-01 | `isCancelled()` returns false before cancel | Initial state | Construct token; assert `isCancelled() == false` |
| TC-CON-CT-02 | `cancel()` then `isCancelled()` returns true | Cancellation delivery | Cancel from main thread; assert true immediately |
| TC-CON-CT-03 | Worker thread stops within 100 ms of cancel | Liveness | Spawn long loop checking token; cancel after 10 ms; assert thread joins within 100 ms |
| TC-CON-CT-04 | Multiple `cancel()` calls are idempotent | Safety | Call `cancel()` 100 times; no exception; state stays cancelled |
