---
title: Folder Structure
icon: material/folder-open
---

# :open_file_folder: Repository Folder Structure

```
Metrics-driven-verfication/
│
├── 📁 0-docs/                          # Documentation
│   ├── 00-Overview/                    # Strategy, use cases, module catalogue
│   ├── 01-Metrics-Matrix/              # Full coverage metrics matrix
│   ├── 02-Agile-Artifacts/             # Sprint quality reports
│   ├── 03-Traceability/                # Requirements ↔ tests traceability
│   └── 04-Dashboards/                  # Coverage dashboards
│
├── 📁 1-src/                           # Source modules (117 .h files + stubs)
│   ├── amp-smp/                        # Asymmetric/Symmetric multi-processing
│   ├── automotive/                     # ADAS, CAN, Diagnostics, Speed
│   ├── avionics/                       # ADC, ARINC429, FlightModes, TMR
│   ├── concurrency/                    # Thread pools, queues, RW locks
│   ├── core/utils/                     # FileHandle (RAII)
│   ├── daq/                            # Data acquisition pipeline
│   ├── embedded/                       # Active Object, HAL, MMIO, FSM
│   ├── embedded_os/                    # CoopScheduler, GPIO HAL, ADCDriver, ISRQueue
│   ├── fault-tolerant/                 # CircuitBreaker, PrimaryBackup, Retry, SelfHeal
│   ├── fault_injection/                # Sensor/Comm/Timing/MemoryFaultInjector
│   ├── hardware/                       # Gpio, CounterISR, MotorController FSM
│   ├── idioms/                         # NonCopyable, pImpl, TypeErasure, ZeroCost
│   ├── medical/                        # CT, DICOM, MRI, Ultrasound
│   ├── modern-cpp/                     # MoveOnly, Optional, RAII, Variant
│   ├── networking/                     # Checksum, RateLimiter, TCP FSM, UDP
│   ├── networking_advanced/            # NICRxRing, PacketScheduler, RDMA, ZeroCopy
│   ├── oilandgas/                      # Alarms, PID, FlowCounter, PressureValidator
│   ├── oop-examples/                   # Shape hierarchy
│   ├── parallel/                       # FalseSharing, MatrixMul, ParallelSum
│   ├── patterns/
│   │   ├── behavioral/                 # Command, Observer, State, Strategy
│   │   ├── creational/                 # Factory, Singleton, Builder
│   │   └── structural/                 # Adapter, Composite, Decorator, Facade
│   ├── performance/                    # BranchPred, Cache, MemPool, SBO
│   ├── pitfalls/                       # BufferOverflow, DanglingRef, DataRace, UAF
│   ├── realtime/                       # Deadline, ISR-Counter, Jitter, RingBuf, Watchdog
│   ├── redundancy/                     # DMR, RedundantComm, SensorFusion, TMRVoter
│   ├── robotics/                       # DiffDrive, MotionQueue, ObstacleDetect, CompFilter
│   ├── safety/                         # BrakeCtrl, RangeActuator, SafeMotor, WatchdogTask
│   ├── sanitizers/                     # ASan/MSan/TSan/UBSan demonstrations
│   ├── security/                       # ConstTime, InputSanitizer, SecureConfig, Packet
│   └── system/                         # FD, MMap, Process, SharedMem, threading/
│
├── 📁 2-integrations/                  # Full integration modules (h + Tests.cpp + TestCases.md)
│   ├── automotive/MiniECU/
│   ├── avionics/NavStack/
│   ├── medical/ImagingPipeline/
│   └── robotics/ControlLoop/
│
├── 📁 2-tests/                         # Test runners
│   ├── unit/CMakeLists.txt             # ~65 unit test targets
│   ├── integration-sw-sw/              # 8 SW-SW integration suites
│   ├── safety/                         # Safety qualification tests
│   ├── security/                       # Security / fuzz tests
│   └── system/MegaIntegration-TestCases.md
│
├── 📁 3-safety_cases/                  # Safety certification artifacts
│   ├── TopLevelSafetyCase/
│   ├── HazardAnalysis/
│   ├── TraceabilityMatrix/
│   └── SafetyArgumentPattern/
│
├── 📁 4-ci/                            # CI/CD pipelines
├── 📁 5-examples/                      # Teaching examples
│   ├── oop/, embedded/, patterns/
│   ├── system/, parallel/, realtime/
│   ├── amp-smp/, white-box/
│   └── domain-specific/
│
└── 📁 docs/                            # This MkDocs website
```

---

## :straight_ruler: Naming Conventions

| Item | Convention | Example |
|------|-----------|---------|
| Source headers | `PascalCase.h` | `CircuitBreaker.h` |
| Test file | `Tests.cpp` | `Tests.cpp` |
| Test cases doc | `TestCases.md` | `TestCases.md` |
| TC identifier | `TC-DOMAIN-MOD-NN` | `TC-SAF-BC-01` |
| Domain prefix | `SCREAMING_SNAKE` | `TC-AVI-TMR-01` |
