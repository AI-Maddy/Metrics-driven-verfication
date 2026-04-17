---
title: Full Metrics Matrix
icon: material/table-large
---

# :table_chart: Full Metrics Matrix

!!! info "Source"
    Derived from `0-docs/01-Metrics-Matrix/Full-Metrics-Matrix.md`

---

## :shield: Safety-Critical Domain Metrics

### Automotive

| Module | Stmt | Branch | MC/DC | State | Mutation | Fuzz | WCET |
|--------|:----:|:------:|:-----:|:-----:|:--------:|:----:|:----:|
| LaneDeparture | 100% | 100% | ✅ | ✅ | ✅ | ❌ | ❌ |
| CANFrame | 100% | 100% | ❌ | ❌ | ✅ | ✅ | ❌ |
| DTCStore | 100% | 100% | ❌ | ✅ | ❌ | ❌ | ❌ |
| SpeedFilter | 100% | 100% | ❌ | ❌ | ✅ | ❌ | ❌ |
| MiniECU | 90%+ | 90%+ | ❌ | ✅ | ❌ | ❌ | ❌ |

### Avionics

| Module | Stmt | Branch | MC/DC | State | WCET |
|--------|:----:|:------:|:-----:|:-----:|:----:|
| AltitudeFromPressure | 100% | 100% | ✅ | ❌ | ❌ |
| WordParser | 100% | 100% | ❌ | ❌ | ❌ |
| Annunciator | 100% | 100% | ❌ | ❌ | ❌ |
| Voter (TMR) | 100% | 100% | ✅ | ✅ | ❌ |
| NavStack | 90%+ | 90%+ | ❌ | ✅ | ❌ |

---

## :gear: Embedded & Real-Time Metrics

| Module | Stmt | Branch | WCET | ISR-Safe | Stress |
|--------|:----:|:------:|:----:|:--------:|:------:|
| GPIO HAL | 100% | 100% | ❌ | ✅ | ❌ |
| CounterISR | 100% | 100% | ✅ (<100µs) | ✅ | ✅ (1M calls) |
| Motor FSM | 100% | 100% | ❌ | ❌ | ❌ |
| Watchdog | 100% | 100% | ❌ | ❌ | ✅ |
| DeadlineMonitor | 100% | 100% | ❌ | ❌ | ❌ |
| JitterMeasurement | 100% | 100% | ❌ | ❌ | ✅ (1K samples) |
| SPSC RingBuffer | 100% | 100% | ✅ (<500ns) | ✅ | ✅ |

---

## :chart_with_upwards_trend: Coverage Progress

!!! tip "Coverage bars animate on scroll"

**Automotive** (safety-critical)
<div class="coverage-bar-wrap">
  <div class="coverage-bar"><div class="coverage-fill" data-pct="100" style="background: linear-gradient(90deg, #e53935, #ef9a9a)"></div></div>
</div>

**Avionics** (safety-critical)
<div class="coverage-bar-wrap">
  <div class="coverage-bar"><div class="coverage-fill" data-pct="100" style="background: linear-gradient(90deg, #3949ab, #7986cb)"></div></div>
</div>

**Medical** (safety-critical)
<div class="coverage-bar-wrap">
  <div class="coverage-bar"><div class="coverage-fill" data-pct="98" style="background: linear-gradient(90deg, #d81b60, #f06292)"></div></div>
</div>

**Embedded & Real-Time**
<div class="coverage-bar-wrap">
  <div class="coverage-bar"><div class="coverage-fill" data-pct="95" style="background: linear-gradient(90deg, #00897b, #4db6ac)"></div></div>
</div>

**Concurrency & Parallel**
<div class="coverage-bar-wrap">
  <div class="coverage-bar"><div class="coverage-fill" data-pct="90" style="background: linear-gradient(90deg, #1e88e5, #64b5f6)"></div></div>
</div>

**Security & Sanitizers**
<div class="coverage-bar-wrap">
  <div class="coverage-bar"><div class="coverage-fill" data-pct="95" style="background: linear-gradient(90deg, #f57c00, #ffb74d)"></div></div>
</div>

**Patterns & Idioms**
<div class="coverage-bar-wrap">
  <div class="coverage-bar"><div class="coverage-fill" data-pct="82" style="background: linear-gradient(90deg, #8e24aa, #ce93d8)"></div></div>
</div>
