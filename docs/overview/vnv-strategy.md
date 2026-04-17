---
title: V&V Strategy
icon: material/strategy
tags: [Safety, Strategy]
---

# :clipboard: V&V Strategy

> **Purpose:** Prove functional correctness, safety, performance, and security of C++ modules across all domains.

---

## :dart: Scope

=== "General C++"
    - OOP (inheritance, polymorphism, templates)
    - Modern C++17/20 (move semantics, `std::optional`, `std::variant`, `std::execution`)
    - RAII, smart pointers, exception safety
    - Design patterns (GoF — all 23)
    - C++ idioms (pImpl, type erasure, zero-cost abstractions)

=== "Embedded C++"
    - Hardware Abstraction Layer (GPIO, timers, UART, SPI)
    - ISR design (`noexcept`, volatile correctness, no heap)
    - State machines (table-driven, hierarchical)
    - Real-time constraints (WCET, jitter, deadline monitoring)
    - Active Object pattern

=== "System C++"
    - POSIX (file descriptors, `mmap`, `fork`/`exec`, shared memory)
    - Threading (mutex, condition variable, RW lock, thread pool)
    - Lock-free data structures (MPMC queue, ring buffer)
    - AMP/SMP memory ordering (`std::atomic`, acquire/release)

---

## :bar_chart: Test Levels

```mermaid
graph TD
    A[🔬 Unit Testing<br/>White-box · MC/DC] --> B[🔗 SW-SW Integration<br/>Module pairs · API contracts]
    B --> C[📡 SW-HW Integration<br/>HAL on target · register verification]
    C --> D[🏭 System Testing<br/>End-to-end · SUT in context]
    D --> E[🔐 Safety Qualification<br/>Evidence · Traceability · Hazard analysis]

    style A fill:#7c4dff,color:#fff
    style B fill:#00897b,color:#fff
    style C fill:#1e88e5,color:#fff
    style D fill:#f57c00,color:#fff
    style E fill:#c62828,color:#fff
```

---

## :test_tube: Coverage Requirements by Domain

| Domain | Statement | Branch | MC/DC | State | Standard |
|--------|:---------:|:------:|:-----:|:-----:|----------|
| Automotive | ✅ 100% | ✅ 100% | ✅ Required | ✅ Full matrix | ISO 26262 ASIL-D |
| Avionics | ✅ 100% | ✅ 100% | ✅ Required | ✅ Full matrix | DO-178C Level A |
| Medical | ✅ 100% | ✅ 100% | ⚠️ Where applicable | ✅ Partial | IEC 62304 Class C |
| Oil & Gas | ✅ 100% | ✅ 100% | ✅ SIL-2 | ✅ Alarm matrix | IEC 61511 |
| Embedded OS | ✅ 100% | ✅ 100% | ⚠️ Where applicable | ✅ ISR paths | IEC 61508 SIL-2 |
| Networking | ✅ 90%+ | ✅ 90%+ | ❌ Not required | ✅ TCP FSM | Internal |
| Patterns / Idioms | ✅ 80%+ | ✅ 80%+ | ❌ Not required | ❌ N/A | Internal |

---

## :bulb: Design-Aware Testing Principles

!!! tip "Principle 1 — Test the Design Intent, not just the code"
    For a `CircuitBreaker`, the design intent is "trip after N failures, recover after timeout".
    Tests must exercise all three states (CLOSED, OPEN, HALF-OPEN) and all transitions.

!!! tip "Principle 2 — Each test obligation maps to a requirement"
    ```
    REQ-SAF-012: BrakeController must enter safe state within 10 ms of sensor fault.
    TC-SAF-BC-02: Inject sensor fault → assert state == SAFE within 10 ms.
    ```

!!! warning "Principle 3 — Mutation tests guard guard-conditions"
    Remove the range check in `PressureValidator`; at least one test must fail.
    If all tests still pass, the test suite has a hole.

!!! danger "Principle 4 — No exception from ISR"
    All ISR-callable functions must be marked `noexcept`.
    Static assert: `static_assert(noexcept(isr.handleInterrupt()))`.

---

## :shield: Safety Standards Mapping

<div class="domain-grid">

<div class="domain-card card-automotive">
<span class="domain-card-icon">🚗</span>
<div class="domain-card-title">ISO 26262</div>
<div class="domain-card-desc">Automotive functional safety. ASIL-A through D. MC/DC required for ASIL-C/D. Full state-transition matrix coverage.</div>
<div class="domain-card-meta"><span class="badge badge-safety">ASIL-D</span><span class="badge badge-asil">MC/DC</span></div>
</div>

<div class="domain-card card-avionics">
<span class="domain-card-icon">✈️</span>
<div class="domain-card-title">DO-178C</div>
<div class="domain-card-desc">Airborne software. Level A: 100% statement, branch, MC/DC. Level B: 100% statement + branch. Exhaustive decision coverage.</div>
<div class="domain-card-meta"><span class="badge badge-asil">Level A</span><span class="badge badge-asil">MC/DC</span></div>
</div>

<div class="domain-card card-medical">
<span class="domain-card-icon">🏥</span>
<div class="domain-card-title">IEC 62304</div>
<div class="domain-card-desc">Medical device software. Class C (life-sustaining): unit test, integration test, system test with traceability requirements.</div>
<div class="domain-card-meta"><span class="badge badge-safety">Class C</span></div>
</div>

<div class="domain-card card-networking">
<span class="domain-card-icon">🏭</span>
<div class="domain-card-title">IEC 61511</div>
<div class="domain-card-desc">Process safety (oil & gas). SIL 1–3. Alarm function testing, sensor validation independence, proof-test intervals.</div>
<div class="domain-card-meta"><span class="badge badge-safety">SIL-2</span></div>
</div>

</div>
