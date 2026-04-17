---
title: DAQ Pipeline
icon: material/network
tags: [Networking]
---

# :satellite: DAQ Pipeline

| Module | Key Test Obligations |
|--------|---------------------|
| `RingBuffer (DAQ)` | Overflow discards oldest, 1M writes no loss, SPSC TSan clean |
| `TimestampCorrector` | Drift correction, monotonic output, sub-µs accuracy |
| `RMS` | Known signal RMS formula, zero signal→0, DC component |
| `ZeroCopyFrame` | Frame data not copied, reference valid until release |
