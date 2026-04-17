# RateLimiter — Test Cases

## What is tested
Token-bucket rate limiter: allows bursts up to capacity, then throttles.

## Why required
Rate-limiter bugs allow DoS through burst over-consumption or incorrectly block
legitimate traffic.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-NET-RL-01 | N requests within burst capacity all admitted | Burst allowed | Request `capacity` times; assert all return true |
| TC-NET-RL-02 | Request above capacity is denied | Throttle | Request `capacity + 1`; assert last returns false |
| TC-NET-RL-03 | Tokens refill at specified rate after wait | Refill | Exhaust; advance mock clock by 1 s; assert N tokens available |
| TC-NET-RL-04 | Refill never exceeds burst capacity | Overflow prevention | Advance clock 1000 s; assert `available() <= capacity` |
