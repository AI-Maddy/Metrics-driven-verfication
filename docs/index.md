---
title: Home
description: Metrics-Driven C++ Verification & Validation — Safety-Critical, Embedded, System, Patterns
hide:
  - navigation
  - toc
---

<div class="hero-banner" markdown>

# :shield: Metrics-Driven Verification

**A complete C++ Verification & Validation learning repository** covering safety-critical systems,
embedded real-time, concurrency, design patterns, and domain-specific engineering.

<div class="hero-buttons">
  <a href="overview/" class="hero-btn hero-btn-primary">
    🗺️ Get Started
  </a>
  <a href="modules/index.md" class="hero-btn hero-btn-secondary">
    🧩 Browse Modules
  </a>
  <a href="flashcards/" class="hero-btn hero-btn-secondary">
    🃏 Flashcards
  </a>
</div>

</div>

<!-- ── Stats bar ──────────────────────────────────────────────────────────── -->
<div class="stats-bar">
  <div class="stat-card">
    <span class="stat-number" data-target="133">133</span>
    <div class="stat-label">📋 TestCases.md</div>
  </div>
  <div class="stat-card">
    <span class="stat-number" data-target="40">40</span>
    <div class="stat-label">🗂️ Domains</div>
  </div>
  <div class="stat-card">
    <span class="stat-number" data-target="117">117</span>
    <div class="stat-label">📦 Modules</div>
  </div>
  <div class="stat-card">
    <span class="stat-number" data-target="8">8</span>
    <div class="stat-label">🔗 Integrations</div>
  </div>
  <div class="stat-card">
    <span class="stat-number" data-target="500">500+</span>
    <div class="stat-label">✅ Test Cases</div>
  </div>
  <div class="stat-card">
    <span class="stat-number" data-target="7">7</span>
    <div class="stat-label">🏭 Industries</div>
  </div>
</div>

---

## :map: Module Domains

<div class="domain-grid">

<a href="modules/safety-critical/" class="domain-card card-safety">
<span class="domain-card-icon">🛡️</span>
<div class="domain-card-title">Safety-Critical Systems</div>
<div class="domain-card-desc">Automotive (ISO 26262), Avionics (DO-178C), Medical (IEC 62304), Robotics, Oil & Gas (IEC 61511)</div>
<div class="domain-card-meta">
  <span class="badge badge-safety">ASIL-D</span>
  <span class="badge badge-asil">DO-178C</span>
  <span class="badge badge-asil">IEC 62304</span>
</div>
</a>

<a href="modules/embedded/" class="domain-card card-embedded">
<span class="domain-card-icon">⚙️</span>
<div class="domain-card-title">Embedded & Real-Time</div>
<div class="domain-card-desc">HAL, GPIO, ISR, RTOS scheduler, watchdogs, deadline monitors, jitter measurement</div>
<div class="domain-card-meta">
  <span class="badge badge-embedded">Embedded C++</span>
  <span class="badge badge-rt">WCET</span>
</div>
</a>

<a href="modules/concurrency/" class="domain-card card-concurrency">
<span class="domain-card-icon">🔀</span>
<div class="domain-card-title">Concurrency & Parallel</div>
<div class="domain-card-desc">Thread pools, MPMC queues, RW locks, SMP shared buffers, NUMA allocators, parallel algorithms</div>
<div class="domain-card-meta">
  <span class="badge badge-cpp20">C++20</span>
  <span class="badge badge-cpp20">std::execution</span>
</div>
</a>

<a href="modules/patterns/" class="domain-card card-pattern">
<span class="domain-card-icon">🏗️</span>
<div class="domain-card-title">Design Patterns</div>
<div class="domain-card-desc">GoF patterns (all 3 categories), C++ idioms (RAII, pImpl, type erasure), modern C++20 features</div>
<div class="domain-card-meta">
  <span class="badge badge-pattern">Creational</span>
  <span class="badge badge-pattern">Structural</span>
  <span class="badge badge-pattern">Behavioral</span>
</div>
</a>

<a href="modules/security/" class="domain-card card-security">
<span class="domain-card-icon">🔒</span>
<div class="domain-card-title">Security & Sanitizers</div>
<div class="domain-card-desc">ASan, TSan, MSan, UBSan, constant-time compare, input sanitization, fault injection</div>
<div class="domain-card-meta">
  <span class="badge badge-security">ASan</span>
  <span class="badge badge-security">TSan</span>
  <span class="badge badge-security">UBSan</span>
</div>
</a>

<a href="modules/networking/" class="domain-card card-networking">
<span class="domain-card-icon">📡</span>
<div class="domain-card-title">Networking & DAQ</div>
<div class="domain-card-desc">TCP/UDP parsers, rate limiting, checksum, RDMA, zero-copy, ring buffers, signal processing</div>
<div class="domain-card-meta">
  <span class="badge badge-network">Zero-Copy</span>
  <span class="badge badge-network">RDMA</span>
</div>
</a>

</div>

---

## :books: What's Inside

=== ":material-shield-check: V&V Strategy"
    The repository implements a full **Verification & Validation** curriculum:

    - **White-box unit tests** with MC/DC, state-transition, and boundary coverage
    - **SW-SW integration tests** exercising module pairs (8 integration suites)
    - **Safety-case documentation** with Hazard Analysis, Traceability Matrices, GSN patterns
    - **Metrics-driven** — every module has measurable coverage obligations

    [Read the full V&V Strategy →](overview/vnv-strategy.md)

=== ":material-test-tube: Test Case Format"
    Each module follows a structured `TestCases.md` format:

    ```markdown
    | TC-ID          | What              | Why required      | How tested          |
    |----------------|-------------------|-------------------|---------------------|
    | TC-SAF-BC-01   | Normal brake cmd  | ISO 26262 ASIL-D  | Input 50%; assert   |
    | TC-SAF-BC-02   | Fault → full brake| Fail-safe         | Inject fault; assert|
    ```

    [Browse all TestCases →](modules/)

=== ":material-chart-bar: Metrics Matrix"
    Coverage requirements per domain:

    | Domain | Required Coverage | Standard |
    |--------|-----------------|----------|
    | Automotive | MC/DC + State Matrix | ISO 26262 ASIL-D |
    | Avionics | 100% statement + MC/DC | DO-178C Level A |
    | Medical | Line + branch + decision | IEC 62304 Class C |
    | Embedded | Branch + WCET bound | IEC 61508 SIL-2 |
    | Security | Fuzz + boundary | OWASP |

    [View Full Metrics Matrix →](metrics/full-matrix.md)

=== ":material-lightning-bolt: Quick Start"
    ```bash
    # Clone and install docs dependencies
    git clone https://github.com/madhavan/Metrics-driven-verfication
    cd Metrics-driven-verfication
    pip install -r requirements-docs.txt

    # Serve locally with live-reload
    mkdocs serve

    # Build static site
    mkdocs build
    ```

    Then open **http://127.0.0.1:8000** in your browser.

---

## :zap: Learning Paths

!!! tip "Choose your path"
    Select the path that matches your focus area.

<div class="domain-grid">

<div class="domain-card card-safety">
<span class="domain-card-icon">🎓</span>
<div class="domain-card-title">Safety Engineer</div>
<div class="domain-card-desc">ISO 26262 → ASIL analysis → Hazard traceability → Safety cases</div>
<div class="domain-card-meta">
  <span class="badge badge-safety">ISO 26262</span>
  <span class="badge badge-asil">DO-178C</span>
</div>
</div>

<div class="domain-card card-embedded">
<span class="domain-card-icon">🔧</span>
<div class="domain-card-title">Embedded Developer</div>
<div class="domain-card-desc">HAL → ISR → FSM → RTOS → Real-time constraints → WCET</div>
<div class="domain-card-meta">
  <span class="badge badge-embedded">HAL</span>
  <span class="badge badge-rt">RTOS</span>
</div>
</div>

<div class="domain-card card-pattern">
<span class="domain-card-icon">📐</span>
<div class="domain-card-title">Software Architect</div>
<div class="domain-card-desc">GoF patterns → C++ idioms → Modern C++20 → Design-aware testing</div>
<div class="domain-card-meta">
  <span class="badge badge-pattern">GoF</span>
  <span class="badge badge-cpp20">C++20</span>
</div>
</div>

</div>

---

## :card_index_dividers: Repository Structure

```
Metrics-driven-verfication/
├── 📁 0-docs/            Strategy, metrics matrix, use cases
├── 📁 1-src/             117 C++ source modules (40 domains)
├── 📁 2-integrations/    4 domain integration modules
├── 📁 2-tests/           Unit + SW-SW integration test runners
├── 📁 3-safety_cases/    SafetyCaseSkeleton, HazardAnalysis, Traceability
├── 📁 4-ci/              CI/CD configuration
├── 📁 5-examples/        OOP, embedded, domain teaching examples
└── 📄 docs/              ← This website
```

!!! info "About this site"
    Built with **Material for MkDocs** · Icons from **Material Design + Font Awesome** ·
    Extensions: **Pymdown · Awesome Pages · Mermaid diagrams**
