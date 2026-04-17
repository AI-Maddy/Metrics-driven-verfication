---
title: Overview
icon: material/map
---

# :map: Overview

<div class="standards-row">
<span class="std-chip std-iso26262">ISO 26262</span>
<span class="std-chip std-do178c">DO-178C</span>
<span class="std-chip std-iec62304">IEC 62304</span>
<span class="std-chip std-iec61511">IEC 61511</span>
<span class="std-chip std-iec61508">IEC 61508</span>
</div>

The **Metrics-Driven Verification** repository is a curated C++ training ground that teaches how to write, test, and certify code across seven safety-critical and system-programming domains.

---

## :books: Documents in this Section

<div class="domain-grid">

<a href="vnv-strategy/" class="domain-card card-safety">
<span class="domain-card-icon">📋</span>
<div class="domain-card-title">V&V Strategy</div>
<div class="domain-card-desc">Master strategy: test levels, design-aware testing, coverage requirements per domain</div>
<div class="domain-card-meta"><span class="badge badge-safety">Required Reading</span></div>
</a>

<a href="vnv-basics/" class="domain-card card-embedded">
<span class="domain-card-icon">🧪</span>
<div class="domain-card-title">V&V Basics</div>
<div class="domain-card-desc">Unit testing fundamentals, boundary analysis, exception-path coverage</div>
<div class="domain-card-meta"><span class="badge badge-embedded">Beginner</span></div>
</a>

<a href="cpp-verification/" class="domain-card card-concurrency">
<span class="domain-card-icon">⚙️</span>
<div class="domain-card-title">C++ Verification</div>
<div class="domain-card-desc">Scope, methodology, and test obligations for General/Embedded/System C++</div>
<div class="domain-card-meta"><span class="badge badge-cpp20">C++20</span></div>
</a>

<a href="considered-modules/" class="domain-card card-pattern">
<span class="domain-card-icon">📦</span>
<div class="domain-card-title">Module Catalogue</div>
<div class="domain-card-desc">All 76 canonical modules across 7 domains with descriptions and ASIL levels</div>
<div class="domain-card-meta"><span class="badge badge-pattern">76 Modules</span></div>
</a>

<a href="use-cases/" class="domain-card card-networking">
<span class="domain-card-icon">🏭</span>
<div class="domain-card-title">Use Cases</div>
<div class="domain-card-desc">Domain use cases: Automotive Display, Robotic Arm, Avionics, Medical Imaging, O&G</div>
<div class="domain-card-meta"><span class="badge badge-network">7 Domains</span></div>
</a>

<a href="folder-structure/" class="domain-card card-security">
<span class="domain-card-icon">🗂️</span>
<div class="domain-card-title">Folder Structure</div>
<div class="domain-card-desc">Repository skeleton with naming conventions and placement rules</div>
<div class="domain-card-meta"><span class="badge badge-security">Reference</span></div>
</a>

</div>

---

## :compass: Design Principles

!!! abstract "Three Laws of this Repository"

    1. **Every module has a TestCases.md** — What / Why / How for each TC
    2. **Every test obligation maps to a standard** — ISO 26262, DO-178C, IEC 62304, etc.
    3. **Coverage is measured, not assumed** — MC/DC, branch, statement, state-transition

!!! info "Test Case ID Convention"
    ```
    TC-{DOMAIN}-{MODULE_ABBREV}-{NUM}
    ```
    Examples: `TC-SAF-BC-01`, `TC-AVI-TMR-01`, `TC-SMP-CS-03`
