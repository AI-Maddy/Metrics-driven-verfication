# PriorityInversion — Test Cases

## What is tested
Priority-inversion pitfall and priority-inheritance solution.

## Why required
Priority inversion famously crashed Mars Pathfinder; the demonstration must
reproduce the bug and verify the fix.

| TC-ID | What | Why | How |
|-------|------|-----|-----|
| TC-RT-PI-01 | Without inheritance: medium-priority task delays high-priority | Pitfall | Three threads; measure high-priority completion time; assert delayed |
| TC-RT-PI-02 | With priority inheritance: high-priority completes on schedule | Fix | Enable inheritance; same scenario; assert no delay |
| TC-RT-PI-03 | No deadlock under priority inheritance | Safety | Run 10 s stress with inheritance; assert no hang |
| TC-RT-PI-04 | TSan clean with inheritance enabled | Thread safety | Run under TSan; no error |
