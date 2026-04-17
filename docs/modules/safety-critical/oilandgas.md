---
title: Oil & Gas
icon: material/oil
tags: [OilAndGas, IEC61511, SIL]
---

# :oil_drum: Oil & Gas — IEC 61511

<div class="standards-row">
<span class="std-chip std-iec61511">IEC 61511 SIL-2</span>
</div>

---

## :jigsaw: Modules

| Module | SIL | Key Test |
|--------|:---:|---------|
| `PressureAlarm` | 2 | Hysteresis trip/clear boundary |
| `PID` | 1 | Integrator windup, output clamp |
| `FlowCounter` | 1 | Pulse × factor = volume, fiscal accuracy |
| `PressureValidator` | 2 | Range, stuck (10× same), spike (Δ > limit) |

---

## :shield: Alarm Hysteresis Test

!!! example "TC-OAG-PA-03 — Hysteresis"
    ```
    Feed 100 bar → ALARM (trip = 100)
    Reduce to 95 bar → still ALARM (clear = 90)
    Reduce to 89 bar → NORMAL ✓
    ```
    The clear setpoint must be **below** the trip setpoint to prevent chattering.
