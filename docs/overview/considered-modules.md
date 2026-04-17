---
title: Module Catalogue
icon: material/package-variant-closed
tags: [Modules, Catalogue]
---

# :package: Module Catalogue

> 76 canonical modules across 7 safety-critical and system-programming domains.

---

## :shield: Safety-Critical Modules

### Automotive (ISO 26262)

| Module | Path | ASIL | Key Test |
|--------|------|:----:|---------|
| LaneDeparture | `automotive/ADAS/LaneDeparture` | B | MC/DC on offset×speed condition |
| CANFrame | `automotive/CAN/CANFrame` | B | DLC 0–15 boundary, CRC flip |
| DTCStore | `automotive/Diagnostics/DTCStore` | B | DTC lifecycle, capacity overflow |
| SpeedFilter | `automotive/Speed/SpeedFilter` | B | Spike rejection, convergence |
| MiniECU | `2-integrations/automotive/MiniECU` | C | End-to-end ECU flow |

### Avionics (DO-178C)

| Module | Path | Level | Key Test |
|--------|------|:-----:|---------|
| AltitudeFromPressure | `avionics/ADC/AltitudeFromPressure` | B | ISA formula, monotonicity |
| WordParser | `avionics/ARINC429/WordParser` | A | Parity, BNR decode |
| Annunciator | `avionics/FlightModes/Annunciator` | A | All mode strings |
| Voter (TMR) | `avionics/TMR/Voter` | A | Single/double fault, no majority |
| NavStack | `2-integrations/avionics/NavStack` | B | Navigation stack integration |

---

## :gear: Embedded & Real-Time Modules

| Module | Path | Key Obligation |
|--------|------|----------------|
| GPIO HAL | `hardware/HAL` | Bit-level register coverage |
| CounterISR | `hardware/ISR` | `noexcept`, 1M stress, WCET |
| MotorController FSM | `hardware/StateMachine` | Full transition matrix |
| TableDrivenFSM | `embedded/StateMachines/TableDrivenFSM` | Guard, entry action |
| ActiveObject | `embedded/ActiveObject` | FIFO, graceful stop |
| Watchdog | `realtime/Watchdog` | Kick cycle, expiry callback |
| DeadlineMonitor | `realtime/DeadlineMonitor` | Miss counter, reset |
| JitterMeasurement | `realtime/JitterMeasurement` | P99 latency, alert |

---

## :lock: Security & Sanitizer Modules

| Module | Path | Tool | Detection |
|--------|------|:----:|-----------|
| HeapOverflow | `sanitizers/ASan/HeapOverflow` | ASan | `heap-buffer-overflow` |
| UninitializedUse | `sanitizers/MSan/UninitializedUse` | MSan | `use-of-uninitialized-value` |
| DataRaceAdvanced | `sanitizers/TSan/DataRaceAdvanced` | TSan | Race on atomics |
| IntegerOverflow | `sanitizers/UBSan/IntegerOverflow` | UBSan | `signed-integer-overflow` |
| ConstantTimeCompare | `security/ConstantTimeCompare` | Timing | Constant-time proof |
| InputSanitizer | `security/InputSanitizer` | Fuzz | 10K random strings |
