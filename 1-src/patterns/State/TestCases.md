# State Pattern — Test Cases

## What is tested
State pattern: delegate behaviour to state object; transitions change active state.

## Why required
Polymorphic state dispatch must cover every state/method combination to ensure
no state silently ignores a message.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-ST-01 | Context in IdleState: `handle()` transitions to ActiveState | Transition | Create context with Idle; call `handle()`; assert state == Active |
| TC-PAT-ST-02 | Context in ActiveState: `handle()` transitions to IdleState | Round-trip | From Active; call `handle()`; assert Idle |
| TC-PAT-ST-03 | Entry action of new state is invoked on transition | Side effects | Mock entry action; transition; assert called |
| TC-PAT-ST-04 | All states handle all events without crash | Robustness | Enumerate (state × event); call each; assert no exception |
