# SelfHealingFSM — Test Cases

## What is tested
FSM that detects stuck state and automatically re-initialises after a watchdog timeout.

## Why required
Self-healing logic is hard to trigger manually; explicit fault-injection tests
are the only reliable way to verify recovery.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-FT-SH-01 | Normal transitions work without self-heal | Baseline | Fire valid events; assert expected states; no heal event |
| TC-FT-SH-02 | Stuck in error state: watchdog fires → INIT | Healing trigger | Enter error state; advance mock clock past timeout; assert state == INIT |
| TC-FT-SH-03 | Heal counter increments on each recovery | Observability | Trigger heal 3 times; assert `healCount() == 3` |
| TC-FT-SH-04 | Max heal attempts exceeded → FATAL state | Safety bound | Exhaust heal attempts; assert state == FATAL |
