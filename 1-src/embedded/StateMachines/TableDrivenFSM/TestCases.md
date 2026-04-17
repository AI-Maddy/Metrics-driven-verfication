# TableDrivenFSM — Test Cases

## What is tested
Table-driven FSM: state-transition table lookup, entry/exit actions, guard conditions.

## Why required
Transition table bugs produce wrong state sequences; full matrix coverage is
required for safety-critical embedded FSMs.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-EMB-FSM-01 | Valid transition: IDLE + EVENT_START → RUNNING | Normal path | Fire event; assert `currentState() == RUNNING` |
| TC-EMB-FSM-02 | Invalid transition ignored: IDLE + EVENT_STOP → stays IDLE | Guard enforcement | Fire illegal event; assert state unchanged |
| TC-EMB-FSM-03 | Entry action executed on state entry | Action coverage | Mock entry callback; fire transition; assert callback called once |
| TC-EMB-FSM-04 | Full transition matrix: all defined transitions reachable | Coverage | Enumerate all (state, event) pairs in table; exercise each |
