# Observer Pattern — Test Cases

## What is tested
Observer pattern: subject notifies all registered observers on state change.

## Why required
Missed or duplicate notifications corrupt observer state; registration/deregistration
correctness must be verified.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-PAT-OBS-01 | Registered observer receives notification | Basic delivery | Register mock; trigger subject; assert `update()` called once |
| TC-PAT-OBS-02 | Two observers both notified | Multi-observer | Register 2 mocks; assert both called |
| TC-PAT-OBS-03 | Deregistered observer not notified | Removal | Register, deregister, trigger; assert `update()` not called |
| TC-PAT-OBS-04 | Observer destroyed while registered: no dangling pointer | Safety | Use `weak_ptr`-based observer; destroy subscriber; trigger; no crash |
