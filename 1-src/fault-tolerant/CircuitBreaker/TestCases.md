# CircuitBreaker — Test Cases

## What is tested
Circuit-breaker FSM: CLOSED → OPEN on failure threshold; HALF-OPEN after timeout.

## Why required
A faulty circuit-breaker either never opens (cascading failure) or never closes
(permanent outage); all state transitions must be verified.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-FT-CB-01 | N consecutive failures opens circuit | Threshold | Inject threshold failures; assert state == OPEN |
| TC-FT-CB-02 | Single success in CLOSED resets failure counter | Counter reset | Inject N-1 failures, then success; assert still CLOSED |
| TC-FT-CB-03 | After timeout OPEN → HALF-OPEN; success → CLOSED | Recovery path | Advance mock clock past timeout; inject success; assert CLOSED |
| TC-FT-CB-04 | Failure in HALF-OPEN → back to OPEN | Re-trip | HALF-OPEN state + failure; assert OPEN |
