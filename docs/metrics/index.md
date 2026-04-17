---
title: Metrics
icon: material/chart-bar
---

# :bar_chart: Metrics

Coverage metrics are **first-class citizens** in this repository. Each module declares its required
coverage level; the CI pipeline enforces it.

---

## :dart: Coverage Tiers

| Tier | Statement | Branch | MC/DC | Usage |
|------|:---------:|:------:|:-----:|-------|
| **ASIL-D / Level A** | 100% | 100% | ✅ | Automotive brake, Avionics voter |
| **ASIL-B / Level B** | 100% | 100% | ⚠️ Required where applicable | Lane departure, AltPress |
| **SIL-2** | 100% | 100% | ✅ For alarms | Oil & gas alarms |
| **IEC 62304 Class C** | 100% | 100% | ⚠️ | Medical imaging |
| **System** | ≥90% | ≥90% | ❌ | Networking, concurrency |
| **Patterns** | ≥80% | ≥80% | ❌ | Design patterns, idioms |

[View Full Metrics Matrix →](full-matrix.md)
