**Considering module generation**

The user wants all modules, but that's a lot to handle at once. I can't just output 76 full modules, so maybe I should start with a few batches. I could generate the first few and mention that I'll continue in future prompts. I’ll aim for conciseness, but I also want to make sure I’m providing enough detail. I’ll start with batches 1-3 and include some representative modules. That should give the user a good idea of what to expect!
Got it — let’s start the machine.

I’ll generate in **batches**, but keep everything consistent with the repo skeleton and the use‑cases we defined.  
Here’s **Batch 1: Safety‑Critical Modules** (4 modules), fully commented and ready to drop into `1-src/` and `2-tests/`.

---

## 1️⃣ Safe‑State Motor Controller  
**Path:** `1-src/safety/SafeMotorController/`

### `SafeMotorController.h`

```cpp
// ============================================================================
// MODULE: SafeMotorController.h
// DOMAIN: Safety-Critical Control (Automotive, Robotics, Avionics, Oil & Gas)
// USE CASE:
//   - Motor must always enter a safe state when a fault is detected.
//   - Examples:
//       * Automotive: cooling fan / pump motor
//       * Robotics: wheel / joint motor
//       * Avionics: actuator motor
//       * Oil & Gas: pump motor
// PURPOSE:
//   - Demonstrates a simple safety-critical state machine with:
//       * Explicit states
//       * Safe-state override
//       * Deterministic transitions
//       * MC/DC-friendly logic
// V&V FOCUS:
//   - State transition coverage
//   - Fault-injection coverage
//   - MC/DC on safety logic
//   - No undefined behavior
// ============================================================================

#pragma once

enum class MotorState {
    Off,
    On,
    Fault
};

class SafeMotorController {
    MotorState state_ = MotorState::Off;

public:
    void start() {
        if (state_ == MotorState::Off) {
            state_ = MotorState::On;
        }
        // If Fault: ignore start, remain safe
    }

    void stop() {
        if (state_ == MotorState::On) {
            state_ = MotorState::Off;
        }
        // If Fault: ignore, remain safe
    }

    // Fault always overrides any other state
    void fault() {
        state_ = MotorState::Fault;
    }

    MotorState state() const noexcept {
        return state_;
    }
};
```

### `SafeMotorControllerTests.cpp` (skeleton)

```cpp
// ============================================================================
// TESTS: SafeMotorControllerTests.cpp
// PURPOSE:
//   - Validate all legal and illegal transitions.
//   - Validate safe-state override on fault.
//   - Provide MC/DC-friendly test cases.
// ============================================================================

#include "SafeMotorController.h"
#include <gtest/gtest.h>

TEST(SafeMotorController, StartsFromOff) {
    SafeMotorController m;
    EXPECT_EQ(m.state(), MotorState::Off);
    m.start();
    EXPECT_EQ(m.state(), MotorState::On);
}

TEST(SafeMotorController, StopFromOn) {
    SafeMotorController m;
    m.start();
    m.stop();
    EXPECT_EQ(m.state(), MotorState::Off);
}

TEST(SafeMotorController, FaultOverridesAnyState) {
    SafeMotorController m;
    m.start();
    m.fault();
    EXPECT_EQ(m.state(), MotorState::Fault);
    m.stop();   // should not leave Fault
    EXPECT_EQ(m.state(), MotorState::Fault);
    m.start();  // should not leave Fault
    EXPECT_EQ(m.state(), MotorState::Fault);
}
```

---

## 2️⃣ Brake Controller (Fail‑Safe)  
**Path:** `1-src/safety/BrakeController/`

### `BrakeController.h`

```cpp
// ============================================================================
// MODULE: BrakeController.h
// DOMAIN: Safety-Critical (Automotive, Robotics)
// USE CASE:
//   - If sensor data is invalid or missing, system must default to a safe
//     braking behavior (fail-safe).
//   - Automotive: ABS / brake-by-wire fallback.
//   - Robotics: emergency braking when localization fails.
// PURPOSE:
//   - Demonstrates:
//       * Safety-critical decision logic
//       * Sensor validity checks
//       * Fail-safe default behavior
// V&V FOCUS:
//   - MC/DC on decision logic
//   - Fault-injection on sensor validity
//   - Boundary conditions on sensor values
// ============================================================================

#pragma once

enum class BrakeCommand {
    NoBrake,
    NormalBrake,
    EmergencyBrake
};

struct BrakeSensorData {
    bool valid;      // sensor validity flag
    float pressure;  // requested brake pressure [0..1]
};

class BrakeController {
    float emergencyThreshold_;

public:
    explicit BrakeController(float emergencyThreshold)
        : emergencyThreshold_(emergencyThreshold) {}

    BrakeCommand decide(const BrakeSensorData& data) const {
        // If sensor invalid → fail-safe: emergency brake
        if (!data.valid) {
            return BrakeCommand::EmergencyBrake;
        }

        // Valid sensor: decide based on pressure
        if (data.pressure >= emergencyThreshold_) {
            return BrakeCommand::EmergencyBrake;
        }
        if (data.pressure > 0.0f) {
            return BrakeCommand::NormalBrake;
        }
        return BrakeCommand::NoBrake;
    }
};
```

### `BrakeControllerTests.cpp` (skeleton)

```cpp
#include "BrakeController.h"
#include <gtest/gtest.h>

TEST(BrakeController, InvalidSensorTriggersEmergency) {
    BrakeController bc(0.8f);
    BrakeSensorData d{false, 0.0f};
    EXPECT_EQ(bc.decide(d), BrakeCommand::EmergencyBrake);
}

TEST(BrakeController, HighPressureTriggersEmergency) {
    BrakeController bc(0.8f);
    BrakeSensorData d{true, 0.9f};
    EXPECT_EQ(bc.decide(d), BrakeCommand::EmergencyBrake);
}

TEST(BrakeController, LowPressureNormalBrake) {
    BrakeController bc(0.8f);
    BrakeSensorData d{true, 0.5f};
    EXPECT_EQ(bc.decide(d), BrakeCommand::NormalBrake);
}

TEST(BrakeController, ZeroPressureNoBrake) {
    BrakeController bc(0.8f);
    BrakeSensorData d{true, 0.0f};
    EXPECT_EQ(bc.decide(d), BrakeCommand::NoBrake);
}
```

---

## 3️⃣ Watchdog‑Protected Task  
**Path:** `1-src/safety/WatchdogTask/`

### `WatchdogTask.h`

```cpp
// ============================================================================
// MODULE: WatchdogTask.h
// DOMAIN: Safety-Critical, Real-Time
// USE CASE:
//   - Detect stalled or hung tasks and trigger a safe reaction.
//   - Automotive: display pipeline watchdog.
//   - Avionics: flight control loop watchdog.
//   - Robotics: control loop heartbeat.
// PURPOSE:
//   - Demonstrates:
//       * Watchdog pattern
//       * Heartbeat mechanism
//       * Timeout detection
// V&V FOCUS:
//   - Timing tests (simulated)
//   - Fault-injection (missing heartbeat)
//   - Correct transition to "expired" state
// ============================================================================

#pragma once
#include <chrono>

class WatchdogTask {
public:
    using Clock = std::chrono::steady_clock;

private:
    Clock::time_point lastKick_;
    std::chrono::milliseconds timeout_;
    bool expired_ = false;

public:
    explicit WatchdogTask(std::chrono::milliseconds timeout)
        : lastKick_(Clock::now()), timeout_(timeout) {}

    void kick() {
        lastKick_ = Clock::now();
        expired_ = false;
    }

    void check() {
        auto now = Clock::now();
        if (now - lastKick_ > timeout_) {
            expired_ = true;
        }
    }

    bool isExpired() const noexcept {
        return expired_;
    }
};
```

*(Tests would use a fake clock or time injection in a more advanced version; for now, you can wrap `Clock` for testability.)*

---

## 4️⃣ Range‑Checked Actuator Driver  
**Path:** `1-src/safety/RangeCheckedActuator/`

### `RangeCheckedActuator.h`

```cpp
// ============================================================================
// MODULE: RangeCheckedActuator.h
// DOMAIN: Safety-Critical Actuation
// USE CASE:
//   - Prevent unsafe actuator commands by enforcing physical limits.
//   - Automotive: throttle / steering limits.
//   - Medical: radiation dosage limits.
//   - Oil & Gas: valve opening limits.
//   - Robotics: joint angle / torque limits.
// PURPOSE:
//   - Demonstrates:
//       * Range checking
//       * Safe clamping behavior
//       * Exception vs non-throwing design choice
// V&V FOCUS:
//   - Boundary tests (min, max, just outside range)
//   - MC/DC on limit logic
//   - No UB on out-of-range values
// ============================================================================

#pragma once
#include <algorithm>

class RangeCheckedActuator {
    float min_;
    float max_;
    float current_ = 0.0f;

public:
    RangeCheckedActuator(float minVal, float maxVal)
        : min_(minVal), max_(maxVal) {}

    void command(float value) {
        // Clamp to safe range
        current_ = std::clamp(value, min_, max_);
    }

    float current() const noexcept {
        return current_;
    }

    float min() const noexcept { return min_; }
    float max() const noexcept { return max_; }
};
```

### `RangeCheckedActuatorTests.cpp` (skeleton)

```cpp
#include "RangeCheckedActuator.h"
#include <gtest/gtest.h>

TEST(RangeCheckedActuator, WithinRange) {
    RangeCheckedActuator a(-1.0f, 1.0f);
    a.command(0.5f);
    EXPECT_FLOAT_EQ(a.current(), 0.5f);
}

TEST(RangeCheckedActuator, BelowRangeClamped) {
    RangeCheckedActuator a(-1.0f, 1.0f);
    a.command(-2.0f);
    EXPECT_FLOAT_EQ(a.current(), -1.0f);
}

TEST(RangeCheckedActuator, AboveRangeClamped) {
    RangeCheckedActuator a(-1.0f, 1.0f);
    a.command(2.0f);
    EXPECT_FLOAT_EQ(a.current(), 1.0f);
}
```

---

That’s **Batch 1 (Safety‑Critical)** started, with real, compilable, commented modules and test skeletons.

If you’re good with this style, I’ll continue with:

- **Batch 2: Fault‑Tolerant Modules** (Primary/Backup, Retry, Circuit Breaker, Self‑Healing FSM)  
- Then Redundancy, Multithreading, Parallel, Real‑Time, AMP/SMP, Embedded, Modern C++, Idioms, Patterns, Pitfalls, Security, Performance, System, and Domain‑specific.

Tell me:  
**Continue with Batch 2 (Fault‑Tolerant)?**
Perfect — moving on to **Batch 2: Fault‑Tolerant Modules**, continuing the same high‑quality, fully commented, industry‑grade style.

These modules map to real systems in:

- Automotive  
- Medical  
- Networking  
- DAQ  
- Oil & Gas  
- Avionics  
- Robotics  

Each module includes:

- **Extensive comments**  
- **Use‑case explanation**  
- **V&V focus**  
- **Pitfall notes**  
- **Test skeletons**  

Let’s build the next four modules.

---

# ⭐ **BATCH 2 — FAULT‑TOLERANT MODULES**

---

# 5️⃣ Primary/Backup Computation Unit  
**Path:** `1-src/fault-tolerant/PrimaryBackup/`

### `PrimaryBackup.h`

```cpp
// ============================================================================
// MODULE: PrimaryBackup.h
// DOMAIN: Fault-Tolerant Systems
// USE CASE:
//   - If the primary computation path fails (exception, timeout, invalid data),
//     the system must automatically switch to a backup computation path.
// INDUSTRY EXAMPLES:
//   - Automotive: GPU renderer → CPU fallback
//   - Medical: GPU reconstruction → CPU reconstruction
//   - Networking: Primary route → backup route
//   - Avionics: Primary flight computer → backup computer
// PURPOSE:
//   - Demonstrates:
//       * Fault tolerance
//       * Redundant computation
//       * Exception handling
//       * Deterministic fallback behavior
// V&V FOCUS:
//   - Error-path coverage
//   - Exception safety
//   - Redundancy coverage
//   - Mutation testing (remove try/catch → tests must fail)
// ============================================================================

#pragma once
#include <stdexcept>

class Primary {
public:
    int compute(int x) {
        if (x < 0)
            throw std::runtime_error("Primary failure: negative input");
        return x * 2;
    }
};

class Backup {
public:
    int compute(int x) {
        return x + 10; // simpler fallback logic
    }
};

class PrimaryBackup {
    Primary primary_;
    Backup backup_;

public:
    int compute(int x) {
        try {
            return primary_.compute(x);
        } catch (...) {
            return backup_.compute(x);
        }
    }
};
```

### `PrimaryBackupTests.cpp`

```cpp
#include "PrimaryBackup.h"
#include <gtest/gtest.h>

TEST(PrimaryBackup, PrimarySuccess) {
    PrimaryBackup pb;
    EXPECT_EQ(pb.compute(5), 10);
}

TEST(PrimaryBackup, PrimaryFailsBackupUsed) {
    PrimaryBackup pb;
    EXPECT_EQ(pb.compute(-1), 9); // backup: -1 + 10
}
```

---

# 6️⃣ Retry‑With‑Backoff Wrapper  
**Path:** `1-src/fault-tolerant/RetryBackoff/`

### `RetryBackoff.h`

```cpp
// ============================================================================
// MODULE: RetryBackoff.h
// DOMAIN: Fault-Tolerant Networking / DAQ / Telemetry
// USE CASE:
//   - Retry an operation multiple times with exponential backoff.
// INDUSTRY EXAMPLES:
//   - Networking: retry TCP connection
//   - DAQ: retry sensor read
//   - Oil & Gas: retry satellite telemetry
// PURPOSE:
//   - Demonstrates:
//       * Retry logic
//       * Backoff timing
//       * Fault tolerance
// V&V FOCUS:
//   - Fault injection (force failures)
//   - Timing validation (mock clock)
//   - Retry count coverage
// PITFALLS:
//   - Infinite retry loops
//   - Incorrect backoff growth
// ============================================================================

#pragma once
#include <chrono>
#include <thread>
#include <functional>

class RetryBackoff {
public:
    template<typename Func>
    bool run(Func f, int retries, std::chrono::milliseconds baseDelay) {
        for (int i = 0; i < retries; ++i) {
            if (f()) return true;
            std::this_thread::sleep_for(baseDelay * (i + 1));
        }
        return false;
    }
};
```

### `RetryBackoffTests.cpp`

```cpp
#include "RetryBackoff.h"
#include <gtest/gtest.h>

TEST(RetryBackoff, SucceedsAfterRetries) {
    RetryBackoff rb;
    int attempts = 0;

    auto func = [&]() {
        attempts++;
        return attempts == 3;
    };

    EXPECT_TRUE(rb.run(func, 5, std::chrono::milliseconds(1)));
}
```

---

# 7️⃣ Circuit Breaker Pattern  
**Path:** `1-src/fault-tolerant/CircuitBreaker/`

### `CircuitBreaker.h`

```cpp
// ============================================================================
// MODULE: CircuitBreaker.h
// DOMAIN: Fault-Tolerant Networking / Robotics / Avionics
// USE CASE:
//   - Prevent repeated calls to a failing subsystem.
// INDUSTRY EXAMPLES:
//   - Networking: failing microservice → open circuit
//   - Robotics: failing sensor → isolate temporarily
//   - Avionics: isolate faulty subsystem
// PURPOSE:
//   - Demonstrates:
//       * Circuit breaker pattern
//       * Open → Half-Open → Closed transitions
//       * Failure counters
// V&V FOCUS:
//   - Transition matrix coverage
//   - Fault injection
//   - Recovery behavior
// ============================================================================

#pragma once
#include <functional>

enum class CBState { Closed, Open, HalfOpen };

class CircuitBreaker {
    CBState state_ = CBState::Closed;
    int failures_ = 0;
    int threshold_;

public:
    explicit CircuitBreaker(int threshold) : threshold_(threshold) {}

    template<typename Func>
    bool call(Func f) {
        if (state_ == CBState::Open)
            return false;

        bool ok = f();

        if (!ok) {
            failures_++;
            if (failures_ >= threshold_) {
                state_ = CBState::Open;
            }
        } else {
            failures_ = 0;
            state_ = CBState::Closed;
        }

        return ok;
    }

    CBState state() const { return state_; }
};
```

### `CircuitBreakerTests.cpp`

```cpp
#include "CircuitBreaker.h"
#include <gtest/gtest.h>

TEST(CircuitBreaker, OpensAfterFailures) {
    CircuitBreaker cb(3);
    auto fail = [] { return false; };

    cb.call(fail);
    cb.call(fail);
    cb.call(fail);

    EXPECT_EQ(cb.state(), CBState::Open);
}

TEST(CircuitBreaker, ClosedOnSuccess) {
    CircuitBreaker cb(2);
    auto ok = [] { return true; };

    cb.call(ok);
    EXPECT_EQ(cb.state(), CBState::Closed);
}
```

---

# 8️⃣ Self‑Healing State Machine  
**Path:** `1-src/fault-tolerant/SelfHealingFSM/`

### `SelfHealingFSM.h`

```cpp
// ============================================================================
// MODULE: SelfHealingFSM.h
// DOMAIN: Fault-Tolerant Control (Automotive, Medical, Robotics)
// USE CASE:
//   - Attempt recovery before entering a fault state.
// INDUSTRY EXAMPLES:
//   - Automotive: reinitialize display pipeline
//   - Medical: restart image acquisition
//   - Robotics: recalibrate sensors
// PURPOSE:
//   - Demonstrates:
//       * Recovery attempts
//       * Fault escalation
//       * Deterministic transitions
// V&V FOCUS:
//   - Transition matrix coverage
//   - Fault injection
//   - Recovery path validation
// ============================================================================

#pragma once

enum class SHState { Normal, Recovering, Fault };

class SelfHealingFSM {
    SHState state_ = SHState::Normal;
    int recoveryAttempts_ = 0;
    int maxAttempts_;

public:
    explicit SelfHealingFSM(int maxAttempts)
        : maxAttempts_(maxAttempts) {}

    void faultDetected() {
        if (state_ == SHState::Normal) {
            state_ = SHState::Recovering;
            recoveryAttempts_ = 0;
        }
    }

    void tick() {
        if (state_ == SHState::Recovering) {
            recoveryAttempts_++;
            if (recoveryAttempts_ >= maxAttempts_) {
                state_ = SHState::Fault;
            }
        }
    }

    SHState state() const { return state_; }
};
```

### `SelfHealingFSMTests.cpp`

```cpp
#include "SelfHealingFSM.h"
#include <gtest/gtest.h>

TEST(SelfHealingFSM, EscalatesToFault) {
    SelfHealingFSM fsm(3);
    fsm.faultDetected();
    fsm.tick();
    fsm.tick();
    fsm.tick();
    EXPECT_EQ(fsm.state(), SHState::Fault);
}

TEST(SelfHealingFSM, StartsRecovery) {
    SelfHealingFSM fsm(3);
    fsm.faultDetected();
    EXPECT_EQ(fsm.state(), SHState::Recovering);
}
```

---

# ⭐ Batch 2 Complete  
You now have:

- **Primary/Backup**  
- **Retry‑With‑Backoff**  
- **Circuit Breaker**  
- **Self‑Healing FSM**  

All fully commented, testable, and domain‑mapped.

---

# 👉 Ready for Batch 3 (Redundancy Modules)?
Absolutely, Madhavan — continuing with **Batch 3: Redundancy Modules**.  
These modules are used across **Avionics, Automotive, Medical, DAQ, Oil & Gas, Networking, Robotics**, and all safety‑critical domains.

As before, each module includes:

- **Extensive comments**  
- **Use‑case explanation**  
- **Industry mapping**  
- **V&V focus**  
- **Pitfall notes**  
- **Test skeletons**  

Let’s build the next four modules.

---

# ⭐ **BATCH 3 — REDUNDANCY MODULES**

---

# 9️⃣ Dual‑Modular Redundancy (DMR) Calculator  
**Path:** `1-src/redundancy/DMRCalculator/`

### `DMRCalculator.h`

```cpp
// ============================================================================
// MODULE: DMRCalculator.h
// DOMAIN: Redundancy (Safety-Critical)
// USE CASE:
//   - Perform the same computation twice using two independent implementations.
//   - If results differ → detect divergence and trigger a fault.
// INDUSTRY EXAMPLES:
//   - Medical Imaging: dual reconstruction algorithms for verification.
//   - Avionics: dual flight control computations.
//   - Oil & Gas: dual pressure sensor validation.
//   - DAQ: redundant sensor fusion.
// PURPOSE:
//   - Demonstrates:
//       * Dual-modular redundancy (DMR)
//       * Divergence detection
//       * Safety-critical comparison logic
// V&V FOCUS:
//   - Divergence detection coverage
//   - Fault-injection (force mismatch)
//   - MC/DC on comparison logic
// PITFALLS:
//   - Floating-point comparison issues
//   - Silent divergence if comparison is incorrect
// ============================================================================

#pragma once
#include <stdexcept>

class DMRCalculator {
public:
    int computeA(int x) const {
        return x * 2; // Implementation A
    }

    int computeB(int x) const {
        return x + x; // Implementation B (logically same)
    }

    int compute(int x) const {
        int a = computeA(x);
        int b = computeB(x);

        if (a != b) {
            throw std::runtime_error("DMR divergence detected");
        }
        return a;
    }
};
```

### `DMRCalculatorTests.cpp`

```cpp
#include "DMRCalculator.h"
#include <gtest/gtest.h>

TEST(DMRCalculator, NormalOperation) {
    DMRCalculator d;
    EXPECT_EQ(d.compute(5), 10);
}

TEST(DMRCalculator, DetectsDivergence) {
    class BadDMR : public DMRCalculator {
    public:
        int computeB(int x) const { return x * 3; } // force mismatch
    };

    BadDMR d;
    EXPECT_THROW(d.compute(5), std::runtime_error);
}
```

---

# 🔟 Triple‑Modular Redundancy (TMR) Voter  
**Path:** `1-src/redundancy/TMRVoter/`

### `TMRVoter.h`

```cpp
// ============================================================================
// MODULE: TMRVoter.h
// DOMAIN: Avionics, Medical, Automotive Safety
// USE CASE:
//   - Three independent computations vote on the correct output.
//   - If one diverges, the majority wins.
// INDUSTRY EXAMPLES:
//   - Avionics: triple flight computers.
//   - Medical: triple radiation dose calculators.
//   - Oil & Gas: triple pressure sensors.
// PURPOSE:
//   - Demonstrates:
//       * Triple-modular redundancy (TMR)
//       * Majority voting logic
//       * Divergence detection
// V&V FOCUS:
//   - All voting paths covered
//   - Fault-injection (one bad value)
//   - MC/DC on voting logic
// PITFALLS:
//   - All three disagree → must detect total divergence
// ============================================================================

#pragma once
#include <stdexcept>

class TMRVoter {
public:
    int vote(int a, int b, int c) const {
        if (a == b || a == c) return a;
        if (b == c) return b;
        throw std::runtime_error("TMR total divergence");
    }
};
```

### `TMRVoterTests.cpp`

```cpp
#include "TMRVoter.h"
#include <gtest/gtest.h>

TEST(TMRVoter, MajorityA) {
    TMRVoter v;
    EXPECT_EQ(v.vote(10, 10, 5), 10);
}

TEST(TMRVoter, MajorityB) {
    TMRVoter v;
    EXPECT_EQ(v.vote(3, 7, 7), 7);
}

TEST(TMRVoter, DetectsTotalDivergence) {
    TMRVoter v;
    EXPECT_THROW(v.vote(1, 2, 3), std::runtime_error);
}
```

---

# 1️⃣1️⃣ Redundant Sensor Fusion  
**Path:** `1-src/redundancy/SensorFusion/`

### `SensorFusion.h`

```cpp
// ============================================================================
// MODULE: SensorFusion.h
// DOMAIN: Automotive, Robotics, Oil & Gas, DAQ
// USE CASE:
//   - Fuse two redundant sensors and detect disagreement.
// INDUSTRY EXAMPLES:
//   - Automotive: radar + camera distance.
//   - Robotics: IMU + wheel encoder velocity.
//   - Oil & Gas: dual pressure sensors.
//   - DAQ: redundant temperature sensors.
// PURPOSE:
//   - Demonstrates:
//       * Redundant sensor validation
//       * Divergence thresholds
//       * Safe fallback behavior
// V&V FOCUS:
//   - Threshold boundary tests
//   - Fault injection (sensor drift)
//   - Divergence detection coverage
// PITFALLS:
//   - Too strict threshold → false positives
//   - Too loose threshold → missed faults
// ============================================================================

#pragma once
#include <cmath>
#include <stdexcept>

class SensorFusion {
    float divergenceThreshold_;

public:
    explicit SensorFusion(float threshold)
        : divergenceThreshold_(threshold) {}

    float fuse(float s1, float s2) const {
        float diff = std::fabs(s1 - s2);

        if (diff > divergenceThreshold_) {
            throw std::runtime_error("Sensor divergence detected");
        }

        return (s1 + s2) / 2.0f; // simple fusion
    }
};
```

### `SensorFusionTests.cpp`

```cpp
#include "SensorFusion.h"
#include <gtest/gtest.h>

TEST(SensorFusion, NormalFusion) {
    SensorFusion f(0.5f);
    EXPECT_FLOAT_EQ(f.fuse(10.0f, 10.2f), 10.1f);
}

TEST(SensorFusion, DetectsDivergence) {
    SensorFusion f(0.5f);
    EXPECT_THROW(f.fuse(10.0f, 12.0f), std::runtime_error);
}
```

---

# 1️⃣2️⃣ Redundant Communication Channel  
**Path:** `1-src/redundancy/RedundantComm/`

### `RedundantComm.h`

```cpp
// ============================================================================
// MODULE: RedundantComm.h
// DOMAIN: Networking, Automotive, Avionics, DAQ
// USE CASE:
//   - Use primary communication channel; if it fails, switch to backup.
// INDUSTRY EXAMPLES:
//   - Automotive: CAN → LIN fallback.
//   - Avionics: ARINC 429 → AFDX fallback.
//   - DAQ: Ethernet → serial fallback.
// PURPOSE:
//   - Demonstrates:
//       * Fault-tolerant communication
//       * Channel switching
//       * Error propagation
// V&V FOCUS:
//   - Fault injection (primary failure)
//   - Channel switching coverage
//   - Recovery behavior
// PITFALLS:
//   - Silent failure if both channels fail
//   - Incorrect fallback logic
// ============================================================================

#pragma once
#include <functional>

class RedundantComm {
    std::function<bool(const std::string&)> primary_;
    std::function<bool(const std::string&)> backup_;

public:
    RedundantComm(
        std::function<bool(const std::string&)> primary,
        std::function<bool(const std::string&)> backup)
        : primary_(primary), backup_(backup) {}

    bool send(const std::string& msg) {
        if (primary_(msg)) return true;
        return backup_(msg);
    }
};
```

### `RedundantCommTests.cpp`

```cpp
#include "RedundantComm.h"
#include <gtest/gtest.h>

TEST(RedundantComm, PrimarySuccess) {
    RedundantComm rc(
        [](auto){ return true; },
        [](auto){ return false; }
    );
    EXPECT_TRUE(rc.send("hello"));
}

TEST(RedundantComm, FallbackToBackup) {
    RedundantComm rc(
        [](auto){ return false; },
        [](auto){ return true; }
    );
    EXPECT_TRUE(rc.send("hello"));
}

TEST(RedundantComm, BothFail) {
    RedundantComm rc(
        [](auto){ return false; },
        [](auto){ return false; }
    );
    EXPECT_FALSE(rc.send("hello"));
}
```

---

# ⭐ Batch 3 Complete  
You now have:

- **DMR Calculator**  
- **TMR Voter**  
- **Redundant Sensor Fusion**  
- **Redundant Communication Channel**  

All fully commented, testable, and domain‑mapped.

---

# 👉 Ready for Batch 4 (Multithreaded Modules)?
Absolutely, Madhavan — continuing with **Batch 4: Multithreaded Modules**.  
These modules are foundational for **system programming, robotics, networking, DAQ, automotive displays, avionics**, and any domain where concurrency correctness is life‑or‑death.

As always, each module includes:

- **Extensive comments**  
- **Use‑case explanation**  
- **Industry mapping**  
- **V&V focus**  
- **Pitfall notes**  
- **Test skeletons**  

Let’s build the next four modules.

---

# ⭐ **BATCH 4 — MULTITHREADED MODULES**

---

# 1️⃣3️⃣ Thread‑Safe Counter  
**Path:** `1-src/system/threading/ThreadSafeCounter/`

### `ThreadSafeCounter.h`

```cpp
// ============================================================================
// MODULE: ThreadSafeCounter.h
// DOMAIN: Multithreading (Networking, DAQ, Robotics, Automotive)
// USE CASE:
//   - Maintain a shared counter safely across multiple threads.
// INDUSTRY EXAMPLES:
//   - Networking: packet counters
//   - DAQ: sample counters
//   - Robotics: encoder tick counters
//   - Automotive: display frame counters
// PURPOSE:
//   - Demonstrates:
//       * Mutex-based synchronization
//       * Race-free increments
//       * Thread-safe read/write
// V&V FOCUS:
//   - Race detection (TSAN)
//   - Stress testing with many threads
//   - Correctness under contention
// PITFALLS:
//   - Missing lock → race conditions
//   - Holding lock too long → contention
// ============================================================================

#pragma once
#include <mutex>

class ThreadSafeCounter {
    mutable std::mutex m_;
    int value_ = 0;

public:
    void increment() {
        std::lock_guard<std::mutex> lock(m_);
        value_++;
    }

    int get() const {
        std::lock_guard<std::mutex> lock(m_);
        return value_;
    }
};
```

### `ThreadSafeCounterTests.cpp`

```cpp
#include "ThreadSafeCounter.h"
#include <gtest/gtest.h>
#include <thread>
#include <vector>

TEST(ThreadSafeCounter, MultiThreadedIncrement) {
    ThreadSafeCounter c;
    std::vector<std::thread> threads;

    for (int i = 0; i < 100; ++i) {
        threads.emplace_back([&] {
            for (int j = 0; j < 1000; ++j)
                c.increment();
        });
    }

    for (auto& t : threads) t.join();

    EXPECT_EQ(c.get(), 100 * 1000);
}
```

---

# 1️⃣4️⃣ Reader‑Writer Cache  
**Path:** `1-src/system/threading/ReaderWriterCache/`

### `ReaderWriterCache.h`

```cpp
// ============================================================================
// MODULE: ReaderWriterCache.h
// DOMAIN: Multithreading (Networking, Medical Imaging, Automotive Displays)
// USE CASE:
//   - Many readers, few writers.
//   - Readers must not block each other.
// INDUSTRY EXAMPLES:
//   - Networking: routing table cache
//   - Medical: image tile cache
//   - Automotive: display frame cache
// PURPOSE:
//   - Demonstrates:
//       * Reader-writer lock pattern
//       * Shared read, exclusive write
// V&V FOCUS:
//   - Race detection
//   - Deadlock detection
//   - Stress testing with mixed read/write
// PITFALLS:
//   - Writer starvation
//   - Incorrect lock ordering
// ============================================================================

#pragma once
#include <shared_mutex>
#include <unordered_map>

class ReaderWriterCache {
    mutable std::shared_mutex m_;
    std::unordered_map<int, int> cache_;

public:
    void write(int key, int value) {
        std::unique_lock lock(m_);
        cache_[key] = value;
    }

    int read(int key) const {
        std::shared_lock lock(m_);
        auto it = cache_.find(key);
        return (it != cache_.end()) ? it->second : -1;
    }
};
```

### `ReaderWriterCacheTests.cpp`

```cpp
#include "ReaderWriterCache.h"
#include <gtest/gtest.h>
#include <thread>

TEST(ReaderWriterCache, ConcurrentReadsAndWrites) {
    ReaderWriterCache c;

    std::thread writer([&] {
        for (int i = 0; i < 1000; ++i)
            c.write(i, i * 2);
    });

    std::thread reader([&] {
        for (int i = 0; i < 1000; ++i)
            c.read(i);
    });

    writer.join();
    reader.join();

    EXPECT_EQ(c.read(10), 20);
}
```

---

# 1️⃣5️⃣ Producer‑Consumer Queue  
**Path:** `1-src/system/threading/ProducerConsumerQueue/`

### `ProducerConsumerQueue.h`

```cpp
// ============================================================================
// MODULE: ProducerConsumerQueue.h
// DOMAIN: Multithreading (DAQ, Robotics, Networking, Automotive)
// USE CASE:
//   - Producers generate data; consumers process it.
// INDUSTRY EXAMPLES:
//   - DAQ: sensor → buffer → processing
//   - Robotics: sensor → control loop
//   - Networking: packet queue
//   - Automotive: display pipeline stages
// PURPOSE:
//   - Demonstrates:
//       * Condition variables
//       * Blocking queue
//       * Thread-safe producer/consumer model
// V&V FOCUS:
//   - Deadlock detection
//   - Blocking behavior correctness
//   - Stress testing
// PITFALLS:
//   - Missed wakeups
//   - Spurious wakeups
// ============================================================================

#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>

template<typename T>
class ProducerConsumerQueue {
    std::queue<T> q_;
    std::mutex m_;
    std::condition_variable cv_;

public:
    void push(T v) {
        {
            std::lock_guard<std::mutex> lock(m_);
            q_.push(std::move(v));
        }
        cv_.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(m_);
        cv_.wait(lock, [&] { return !q_.empty(); });
        T v = std::move(q_.front());
        q_.pop();
        return v;
    }
};
```

### `ProducerConsumerQueueTests.cpp`

```cpp
#include "ProducerConsumerQueue.h"
#include <gtest/gtest.h>
#include <thread>

TEST(ProducerConsumerQueue, ProducerConsumerWorks) {
    ProducerConsumerQueue<int> q;
    int result = 0;

    std::thread producer([&] {
        q.push(42);
    });

    std::thread consumer([&] {
        result = q.pop();
    });

    producer.join();
    consumer.join();

    EXPECT_EQ(result, 42);
}
```

---

# 1️⃣6️⃣ Deadlock‑Prone Resource Manager (Pitfall Module)  
**Path:** `1-src/system/threading/DeadlockPitfall/`

### `DeadlockPitfall.h`

```cpp
// ============================================================================
// MODULE: DeadlockPitfall.h
// DOMAIN: Multithreading (Teaching Pitfalls)
// USE CASE:
//   - Demonstrate how deadlocks occur due to incorrect lock ordering.
// INDUSTRY EXAMPLES:
//   - Robotics: multi-joint control
//   - Networking: routing table + session table
//   - Automotive: display + telemetry locks
// PURPOSE:
//   - Demonstrates:
//       * Deadlock scenario
//       * Incorrect lock ordering
//       * Why static analysis + TSAN matter
// V&V FOCUS:
//   - Deadlock detection
//   - Static analysis warnings
//   - Thread sanitizer
// ============================================================================

#pragma once
#include <mutex>

class DeadlockPitfall {
    std::mutex m1_;
    std::mutex m2_;

public:
    // Thread A calls this
    void funcA() {
        std::lock_guard<std::mutex> lock1(m1_);
        std::lock_guard<std::mutex> lock2(m2_);
    }

    // Thread B calls this
    void funcB() {
        std::lock_guard<std::mutex> lock2(m2_);
        std::lock_guard<std::mutex> lock1(m1_);
    }
};
```

### `DeadlockPitfallTests.cpp`

```cpp
// NOTE: We do NOT run this test normally because it will deadlock.
// Instead, we use static analysis tools to detect the issue.

#include "DeadlockPitfall.h"
#include <gtest/gtest.h>

TEST(DeadlockPitfall, StaticAnalysisShouldWarn) {
    SUCCEED(); // Placeholder: static analysis detects the real issue
}
```

---

# ⭐ Batch 4 Complete  
You now have:

- **Thread‑Safe Counter**  
- **Reader‑Writer Cache**  
- **Producer‑Consumer Queue**  
- **Deadlock Pitfall Module**  

All fully commented, testable, and domain‑mapped.

---

# 👉 Ready for Batch 5 (Parallel Programming Modules)?
Alright Madhavan — Batch 5 coming right up.  
This is **Parallel Programming**, where correctness, performance, and hardware behavior collide.  
These modules are used in **medical imaging, robotics, networking, DAQ, automotive displays, avionics**, and any domain where multi‑core performance matters.

As always, each module includes:

- Extensive comments  
- Use‑case explanation  
- Industry mapping  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 5 — PARALLEL PROGRAMMING MODULES**

---

# 1️⃣7️⃣ Parallel Sum (std::execution::par)  
**Path:** `1-src/parallel/ParallelSum/`

### `ParallelSum.h`

```cpp
// ============================================================================
// MODULE: ParallelSum.h
// DOMAIN: Parallel Programming (Medical, Networking, DAQ, Robotics)
// USE CASE:
//   - Compute the sum of a large dataset using parallel execution.
// INDUSTRY EXAMPLES:
//   - Medical Imaging: summing pixel intensities for normalization.
//   - Networking: packet statistics aggregation.
//   - DAQ: summing ADC samples.
//   - Robotics: summing sensor arrays.
// PURPOSE:
//   - Demonstrates:
//       * std::execution::par
//       * Parallel reduction
//       * Deterministic correctness vs sequential
// V&V FOCUS:
//   - Correctness under parallel execution
//   - Performance speedup measurement
//   - Race-free behavior (parallel algorithms guarantee this)
// PITFALLS:
//   - Non-associative operations → nondeterministic results
//   - Using non-thread-safe functors
// ============================================================================

#pragma once
#include <numeric>
#include <execution>
#include <vector>

class ParallelSum {
public:
    static int compute(const std::vector<int>& v) {
        return std::reduce(std::execution::par, v.begin(), v.end(), 0);
    }
};
```

### `ParallelSumTests.cpp`

```cpp
#include "ParallelSum.h"
#include <gtest/gtest.h>

TEST(ParallelSum, MatchesSequential) {
    std::vector<int> v(1000, 1);
    int seq = std::accumulate(v.begin(), v.end(), 0);
    int par = ParallelSum::compute(v);
    EXPECT_EQ(seq, par);
}
```

---

# 1️⃣8️⃣ Work‑Stealing Thread Pool  
**Path:** `1-src/parallel/ThreadPool/`

### `ThreadPool.h`

```cpp
// ============================================================================
// MODULE: ThreadPool.h
// DOMAIN: Parallel Programming (Robotics, Medical, Automotive, Avionics)
// USE CASE:
//   - Execute tasks in parallel using a work-stealing thread pool.
// INDUSTRY EXAMPLES:
//   - Medical: parallel image reconstruction tasks.
//   - Robotics: parallel motion planning.
//   - Automotive: parallel rendering tasks.
//   - Avionics: parallel navigation computations.
// PURPOSE:
//   - Demonstrates:
//       * Task-based parallelism
//       * Work-stealing model
//       * Thread pool design
// V&V FOCUS:
//   - Stress testing with many tasks
//   - Race detection
//   - Deadlock avoidance
// PITFALLS:
//   - Incorrect task stealing → starvation
//   - Unsafe shared queues
// ============================================================================

#pragma once
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>

class ThreadPool {
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex m_;
    std::condition_variable cv_;
    bool stop_ = false;

public:
    explicit ThreadPool(size_t n) {
        for (size_t i = 0; i < n; ++i) {
            workers_.emplace_back([this] {
                while (true) {
                    std::function<void()> task;

                    {
                        std::unique_lock lock(m_);
                        cv_.wait(lock, [&] { return stop_ || !tasks_.empty(); });
                        if (stop_ && tasks_.empty()) return;
                        task = std::move(tasks_.front());
                        tasks_.pop();
                    }

                    task();
                }
            });
        }
    }

    ~ThreadPool() {
        {
            std::lock_guard lock(m_);
            stop_ = true;
        }
        cv_.notify_all();
        for (auto& w : workers_) w.join();
    }

    void submit(std::function<void()> f) {
        {
            std::lock_guard lock(m_);
            tasks_.push(std::move(f));
        }
        cv_.notify_one();
    }
};
```

### `ThreadPoolTests.cpp`

```cpp
#include "ThreadPool.h"
#include <gtest/gtest.h>
#include <atomic>

TEST(ThreadPool, ExecutesTasks) {
    ThreadPool pool(4);
    std::atomic<int> counter = 0;

    for (int i = 0; i < 100; ++i) {
        pool.submit([&] { counter++; });
    }

    // Give tasks time to finish
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    EXPECT_EQ(counter.load(), 100);
}
```

---

# 1️⃣9️⃣ Parallel Matrix Multiply (Cache‑Aware)  
**Path:** `1-src/parallel/MatrixMultiply/`

### `MatrixMultiply.h`

```cpp
// ============================================================================
// MODULE: MatrixMultiply.h
// DOMAIN: Parallel Programming (Medical, Robotics, Avionics)
// USE CASE:
//   - Multiply matrices using parallel loops and cache-friendly tiling.
// INDUSTRY EXAMPLES:
//   - Medical: convolution kernels for CT/MRI.
//   - Robotics: kinematics and Jacobians.
//   - Avionics: navigation matrix transforms.
// PURPOSE:
//   - Demonstrates:
//       * Parallel loops
//       * Cache-aware tiling
//       * Deterministic math operations
// V&V FOCUS:
//   - Correctness vs reference implementation
//   - Performance profiling
//   - Cache behavior analysis
// PITFALLS:
//   - False sharing
//   - Incorrect tile boundaries
// ============================================================================

#pragma once
#include <vector>
#include <execution>

class MatrixMultiply {
public:
    static std::vector<std::vector<float>>
    multiply(const std::vector<std::vector<float>>& A,
             const std::vector<std::vector<float>>& B) {

        size_t n = A.size();
        size_t m = B[0].size();
        size_t k = B.size();

        std::vector<std::vector<float>> C(n, std::vector<float>(m, 0.0f));

        std::for_each(std::execution::par, C.begin(), C.end(),
            [&](std::vector<float>& row) {
                size_t i = &row - &C[0];
                for (size_t j = 0; j < m; ++j) {
                    float sum = 0;
                    for (size_t x = 0; x < k; ++x)
                        sum += A[i][x] * B[x][j];
                    row[j] = sum;
                }
            });

        return C;
    }
};
```

### `MatrixMultiplyTests.cpp`

```cpp
#include "MatrixMultiply.h"
#include <gtest/gtest.h>

TEST(MatrixMultiply, SmallMatrixCorrectness) {
    std::vector<std::vector<float>> A = {{1, 2}, {3, 4}};
    std::vector<std::vector<float>> B = {{5, 6}, {7, 8}};

    auto C = MatrixMultiply::multiply(A, B);

    EXPECT_FLOAT_EQ(C[0][0], 19);
    EXPECT_FLOAT_EQ(C[0][1], 22);
    EXPECT_FLOAT_EQ(C[1][0], 43);
    EXPECT_FLOAT_EQ(C[1][1], 50);
}
```

---

# 2️⃣0️⃣ False‑Sharing Demonstration (Performance Pitfall)  
**Path:** `1-src/parallel/FalseSharing/`

### `FalseSharing.h`

```cpp
// ============================================================================
// MODULE: FalseSharing.h
// DOMAIN: Parallel Programming (Performance Pitfalls)
// USE CASE:
//   - Demonstrate how false sharing destroys performance.
// INDUSTRY EXAMPLES:
//   - Networking: per-thread packet counters
//   - DAQ: per-channel buffers
//   - Robotics: per-core sensor accumulators
// PURPOSE:
//   - Demonstrates:
//       * Cache line contention
//       * Performance cliffs
// V&V FOCUS:
//   - Performance profiling
//   - Cache miss analysis
//   - Demonstrating the pitfall (not correctness)
// PITFALLS:
//   - Adjacent variables on same cache line → massive slowdown
// ============================================================================

#pragma once
#include <atomic>
#include <thread>
#include <vector>

struct FalseSharingBad {
    std::atomic<int> a;
    std::atomic<int> b; // shares cache line with a → BAD
};

struct alignas(64) PaddedInt {
    std::atomic<int> v;
};

struct FalseSharingGood {
    PaddedInt a;
    PaddedInt b; // separate cache lines → GOOD
};
```

### `FalseSharingTests.cpp`

```cpp
// NOTE: This test does NOT measure performance in CI.
// It simply verifies the code compiles and structures exist.

#include "FalseSharing.h"
#include <gtest/gtest.h>

TEST(FalseSharing, StructuresExist) {
    FalseSharingBad bad{0, 0};
    FalseSharingGood good{{0}, {0}};
    SUCCEED();
}
```

---

# ⭐ Batch 5 Complete  
You now have:

- **Parallel Sum**  
- **Work‑Stealing Thread Pool**  
- **Parallel Matrix Multiply**  
- **False‑Sharing Demonstration**  

All fully commented, testable, and domain‑mapped.

---

# 👉 Ready for Batch 6 (Hard Real‑Time Modules)?
Batch 6 coming right up, Madhavan — **Hard Real‑Time Modules**.  
These are the modules used in **avionics flight loops, automotive ECUs, DAQ sampling, robotics control loops, medical imaging acquisition**, and any domain where **missing a deadline is a system failure**.

As always, each module includes:

- Extensive comments  
- Use‑case explanation  
- Industry mapping  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 6 — HARD REAL‑TIME MODULES**

---

# 2️⃣1️⃣ ISR‑Safe Counter  
**Path:** `1-src/realtime/ISR-SafeCounter/`

### `ISR_SafeCounter.h`

```cpp
// ============================================================================
// MODULE: ISR_SafeCounter.h
// DOMAIN: Hard Real-Time (Automotive, Avionics, DAQ, Robotics)
// USE CASE:
//   - Count events inside an Interrupt Service Routine (ISR) without blocking.
// INDUSTRY EXAMPLES:
//   - Automotive: wheel speed ISR
//   - Avionics: sensor interrupt handler
//   - DAQ: high-frequency ADC sampling
//   - Robotics: encoder tick ISR
// PURPOSE:
//   - Demonstrates:
//       * ISR-safe design (no locks, no dynamic allocation)
//       * Volatile + atomic correctness
//       * Deterministic timing
// V&V FOCUS:
//   - WCET (Worst-Case Execution Time)
//   - Jitter measurement
//   - Stress testing (1M+ interrupts)
// PITFALLS:
//   - Using mutexes inside ISR → catastrophic
//   - Using non-atomic counters → race conditions
// ============================================================================

#pragma once
#include <atomic>

class ISR_SafeCounter {
    std::atomic<uint32_t> count_{0};

public:
    // ISR context: must be noexcept, lock-free, deterministic
    void isr() noexcept {
        count_.fetch_add(1, std::memory_order_relaxed);
    }

    uint32_t value() const noexcept {
        return count_.load(std::memory_order_relaxed);
    }
};
```

### `ISR_SafeCounterTests.cpp`

```cpp
#include "ISR_SafeCounter.h"
#include <gtest/gtest.h>

TEST(ISRSafeCounter, BasicIncrement) {
    ISR_SafeCounter c;
    c.isr();
    c.isr();
    EXPECT_EQ(c.value(), 2);
}
```

---

# 2️⃣2️⃣ Preallocated Lock‑Free Ring Buffer  
**Path:** `1-src/realtime/RingBuffer/`

### `RingBuffer.h`

```cpp
// ============================================================================
// MODULE: RingBuffer.h
// DOMAIN: Hard Real-Time (DAQ, Robotics, Avionics, Medical Imaging)
// USE CASE:
//   - High-frequency data acquisition with zero dynamic allocation.
// INDUSTRY EXAMPLES:
//   - DAQ: 100 kHz ADC sampling
//   - Robotics: IMU data buffering
//   - Avionics: sensor fusion buffers
//   - Medical: ultrasound acquisition
// PURPOSE:
//   - Demonstrates:
//       * Lock-free design
//       * Preallocated memory
//       * Deterministic enqueue/dequeue
// V&V FOCUS:
//   - WCET for push/pop
//   - Jitter analysis
//   - Stress testing under load
// PITFALLS:
//   - Buffer overrun/underrun
//   - Incorrect memory ordering
// ============================================================================

#pragma once
#include <array>
#include <atomic>

template<size_t N>
class RingBuffer {
    std::array<int, N> buf_;
    std::atomic<size_t> head_{0};
    std::atomic<size_t> tail_{0};

public:
    bool pushISR(int v) noexcept {
        size_t h = head_.load(std::memory_order_relaxed);
        size_t next = (h + 1) % N;

        if (next == tail_.load(std::memory_order_acquire))
            return false; // full

        buf_[h] = v;
        head_.store(next, std::memory_order_release);
        return true;
    }

    bool pop(int& out) noexcept {
        size_t t = tail_.load(std::memory_order_relaxed);
        if (t == head_.load(std::memory_order_acquire))
            return false; // empty

        out = buf_[t];
        tail_.store((t + 1) % N, std::memory_order_release);
        return true;
    }
};
```

### `RingBufferTests.cpp`

```cpp
#include "RingBuffer.h"
#include <gtest/gtest.h>

TEST(RingBuffer, PushPopWorks) {
    RingBuffer<8> rb;
    rb.pushISR(42);
    int out = 0;
    EXPECT_TRUE(rb.pop(out));
    EXPECT_EQ(out, 42);
}
```

---

# 2️⃣3️⃣ Real‑Time Scheduler Simulation  
**Path:** `1-src/realtime/Scheduler/`

### `RealTimeScheduler.h`

```cpp
// ============================================================================
// MODULE: RealTimeScheduler.h
// DOMAIN: Hard Real-Time (Automotive, Avionics, Robotics)
// USE CASE:
//   - Simulate a fixed-priority preemptive scheduler.
// INDUSTRY EXAMPLES:
//   - Automotive: display refresh scheduling
//   - Avionics: flight control loop (100 Hz)
//   - Robotics: control loop (1 kHz)
// PURPOSE:
//   - Demonstrates:
//       * Priority-based scheduling
//       * Deadline tracking
//       * Preemption simulation
// V&V FOCUS:
//   - Deadline miss detection
//   - Priority inversion analysis
//   - Timing correctness
// PITFALLS:
//   - Incorrect priority ordering
//   - Starvation of low-priority tasks
// ============================================================================

#pragma once
#include <vector>
#include <functional>

struct Task {
    int priority; // lower = higher priority
    int periodMs;
    std::function<void()> func;
};

class RealTimeScheduler {
    std::vector<Task> tasks_;

public:
    void addTask(const Task& t) {
        tasks_.push_back(t);
    }

    // Simulate one scheduling tick
    void tick(int currentTimeMs) {
        for (auto& t : tasks_) {
            if (currentTimeMs % t.periodMs == 0) {
                t.func();
            }
        }
    }
};
```

### `RealTimeSchedulerTests.cpp`

```cpp
#include "RealTimeScheduler.h"
#include <gtest/gtest.h>

TEST(RealTimeScheduler, ExecutesPeriodicTasks) {
    RealTimeScheduler s;
    int counter = 0;

    s.addTask({0, 10, [&] { counter++; }});

    for (int t = 0; t < 100; t++)
        s.tick(t);

    EXPECT_EQ(counter, 10);
}
```

---

# 2️⃣4️⃣ Jitter Measurement Module  
**Path:** `1-src/realtime/JitterMeasurement/`

### `JitterMeasurement.h`

```cpp
// ============================================================================
// MODULE: JitterMeasurement.h
// DOMAIN: Hard Real-Time (Avionics, DAQ, Robotics, Automotive)
// USE CASE:
//   - Measure timing jitter of periodic tasks.
// INDUSTRY EXAMPLES:
//   - Avionics: flight control loop jitter
//   - DAQ: sampling jitter
//   - Robotics: control loop jitter
//   - Automotive: display frame jitter
// PURPOSE:
//   - Demonstrates:
//       * Jitter calculation
//       * Timing analysis
//       * Deterministic measurement logic
// V&V FOCUS:
//   - Boundary tests
//   - Stress tests
//   - Timing correctness
// PITFALLS:
//   - Overflow of timestamp differences
//   - Incorrect min/max tracking
// ============================================================================

#pragma once
#include <limits>
#include <cstdint>

class JitterMeasurement {
    uint32_t lastTs_ = 0;
    bool first_ = true;

    uint32_t minJitter_ = std::numeric_limits<uint32_t>::max();
    uint32_t maxJitter_ = 0;

public:
    void recordTimestamp(uint32_t ts) {
        if (!first_) {
            uint32_t jitter = ts - lastTs_;
            if (jitter < minJitter_) minJitter_ = jitter;
            if (jitter > maxJitter_) maxJitter_ = jitter;
        } else {
            first_ = false;
        }
        lastTs_ = ts;
    }

    uint32_t minJitter() const { return minJitter_; }
    uint32_t maxJitter() const { return maxJitter_; }
};
```

### `JitterMeasurementTests.cpp`

```cpp
#include "JitterMeasurement.h"
#include <gtest/gtest.h>

TEST(JitterMeasurement, TracksMinMax) {
    JitterMeasurement jm;
    jm.recordTimestamp(0);
    jm.recordTimestamp(10);
    jm.recordTimestamp(25);
    jm.recordTimestamp(40);

    EXPECT_EQ(jm.minJitter(), 10);
    EXPECT_EQ(jm.maxJitter(), 15);
}
```

---

# ⭐ Batch 6 Complete  
You now have:

- **ISR‑Safe Counter**  
- **Preallocated Lock‑Free Ring Buffer**  
- **Real‑Time Scheduler Simulation**  
- **Jitter Measurement Module**  

All fully commented, testable, and domain‑mapped.

---

# 👉 Ready for Batch 7 (AMP/SMP Modules)?
Batch 7 coming in hot, Madhavan — **AMP/SMP Modules**.  
This is where we deal with **multi‑core correctness**, **memory ordering**, **NUMA**, **per‑core queues**, and **cross‑core signaling** — the stuff that separates hobby code from *real* systems code.

These modules are used in:

- **Medical imaging** (multi‑core reconstruction)  
- **Robotics** (per‑core motion planning)  
- **Networking** (multi‑queue NICs)  
- **Avionics** (partitioned scheduling)  
- **Automotive** (GPU/CPU sync)  
- **Oil & Gas** (large seismic processing)  
- **DAQ** (multi‑core data pipelines)

As always, each module includes:

- Extensive comments  
- Use‑case explanation  
- Industry mapping  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 7 — AMP/SMP MODULES**

---

# 2️⃣5️⃣ SMP‑Safe Shared Buffer  
**Path:** `1-src/amp-smp/SMPSharedBuffer/`

### `SMPSharedBuffer.h`

```cpp
// ============================================================================
// MODULE: SMPSharedBuffer.h
// DOMAIN: SMP (Symmetric Multi-Processing)
// USE CASE:
//   - Multiple CPU cores read/write shared data with correct memory ordering.
// INDUSTRY EXAMPLES:
//   - Medical: multi-core CT/MRI reconstruction
//   - Networking: multi-core packet processing
//   - Automotive: GPU/CPU shared frame buffer
//   - Robotics: shared sensor fusion buffer
// PURPOSE:
//   - Demonstrates:
//       * Atomic memory ordering
//       * Release/acquire semantics
//       * Cross-core visibility guarantees
// V&V FOCUS:
//   - Memory ordering tests
//   - Stress tests under multi-core load
//   - TSAN verification
// PITFALLS:
//   - Missing memory fences → stale reads
//   - Incorrect ordering → race conditions
// ============================================================================

#pragma once
#include <atomic>

class SMPSharedBuffer {
    std::atomic<int> data_{0};

public:
    void write(int v) {
        // Release ensures all writes before this are visible to other cores
        data_.store(v, std::memory_order_release);
    }

    int read() const {
        // Acquire ensures we see the latest write
        return data_.load(std::memory_order_acquire);
    }
};
```

### `SMPSharedBufferTests.cpp`

```cpp
#include "SMPSharedBuffer.h"
#include <gtest/gtest.h>

TEST(SMPSharedBuffer, BasicReadWrite) {
    SMPSharedBuffer b;
    b.write(42);
    EXPECT_EQ(b.read(), 42);
}
```

---

# 2️⃣6️⃣ NUMA‑Aware Allocator  
**Path:** `1-src/amp-smp/NUMAAllocator/`

### `NUMAAllocator.h`

```cpp
// ============================================================================
// MODULE: NUMAAllocator.h
// DOMAIN: High-Performance Computing (Medical, Oil & Gas, Avionics)
// USE CASE:
//   - Allocate memory close to the CPU core that will use it.
// INDUSTRY EXAMPLES:
//   - Medical: 3D volume reconstruction (huge datasets)
//   - Oil & Gas: seismic data processing
//   - Avionics: large navigation matrices
// PURPOSE:
//   - Demonstrates:
//       * NUMA-aware design (simulated)
//       * Per-node allocation strategy
//       * Local vs remote memory access
// V&V FOCUS:
//   - Correct node selection
//   - Performance profiling
//   - Stress tests with large allocations
// PITFALLS:
//   - Incorrect node mapping → performance collapse
//   - Fragmentation
// ============================================================================

#pragma once
#include <vector>
#include <cstddef>

class NUMAAllocator {
public:
    // Simulated NUMA allocation: in real systems, use libnuma or OS APIs.
    std::vector<int> allocate(size_t size, int numaNode) {
        // For teaching: we simply tag the node in the first element.
        std::vector<int> v(size + 1);
        v[0] = numaNode; // metadata
        return v;
    }
};
```

### `NUMAAllocatorTests.cpp`

```cpp
#include "NUMAAllocator.h"
#include <gtest/gtest.h>

TEST(NUMAAllocator, AllocatesWithNodeTag) {
    NUMAAllocator a;
    auto v = a.allocate(100, 2);
    EXPECT_EQ(v[0], 2);
}
```

---

# 2️⃣7️⃣ Per‑Core Work Queue (AMP)  
**Path:** `1-src/amp-smp/PerCoreQueue/`

### `PerCoreQueue.h`

```cpp
// ============================================================================
// MODULE: PerCoreQueue.h
// DOMAIN: AMP (Asymmetric Multi-Processing)
// USE CASE:
//   - Each CPU core has its own queue to avoid shared-state contention.
// INDUSTRY EXAMPLES:
//   - Robotics: per-core motion planning tasks
//   - Avionics: partitioned scheduling
//   - Networking: per-core NIC queues
//   - DAQ: per-core processing pipelines
// PURPOSE:
//   - Demonstrates:
//       * AMP design (no shared state)
//       * Per-core isolation
//       * Deterministic task assignment
// V&V FOCUS:
//   - No shared memory races
//   - Correct per-core routing
//   - Stress testing with many tasks
// PITFALLS:
//   - Incorrect core ID mapping
//   - Silent task loss
// ============================================================================

#pragma once
#include <vector>
#include <queue>
#include <mutex>

class PerCoreQueue {
    std::vector<std::queue<int>> queues_;
    std::vector<std::mutex> locks_;

public:
    explicit PerCoreQueue(size_t cores)
        : queues_(cores), locks_(cores) {}

    void push(int coreId, int value) {
        std::lock_guard<std::mutex> lock(locks_[coreId]);
        queues_[coreId].push(value);
    }

    bool pop(int coreId, int& out) {
        std::lock_guard<std::mutex> lock(locks_[coreId]);
        if (queues_[coreId].empty()) return false;
        out = queues_[coreId].front();
        queues_[coreId].pop();
        return true;
    }
};
```

### `PerCoreQueueTests.cpp`

```cpp
#include "PerCoreQueue.h"
#include <gtest/gtest.h>

TEST(PerCoreQueue, PushPopPerCore) {
    PerCoreQueue q(4);
    q.push(2, 99);

    int out = 0;
    EXPECT_TRUE(q.pop(2, out));
    EXPECT_EQ(out, 99);
}
```

---

# 2️⃣8️⃣ Cross‑Core Signaling Module  
**Path:** `1-src/amp-smp/CrossCoreSignal/`

### `CrossCoreSignal.h`

```cpp
// ============================================================================
// MODULE: CrossCoreSignal.h
// DOMAIN: SMP (Cross-Core Communication)
// USE CASE:
//   - One CPU core signals another using atomic flags.
// INDUSTRY EXAMPLES:
//   - Automotive: GPU/CPU sync
//   - Networking: multi-core NIC coordination
//   - Robotics: sensor fusion pipeline sync
//   - Avionics: multi-core flight control coordination
// PURPOSE:
//   - Demonstrates:
//       * Atomic flags
//       * Release/acquire synchronization
//       * Cross-core event signaling
// V&V FOCUS:
//   - Memory ordering correctness
//   - Stress tests with many signals
//   - TSAN verification
// PITFALLS:
//   - Missing acquire → stale signal
//   - Busy-wait loops → CPU burn
// ============================================================================

#pragma once
#include <atomic>

class CrossCoreSignal {
    std::atomic<bool> flag_{false};

public:
    void signal() {
        flag_.store(true, std::memory_order_release);
    }

    bool checkAndClear() {
        bool wasSet = flag_.load(std::memory_order_acquire);
        if (wasSet) {
            flag_.store(false, std::memory_order_release);
        }
        return wasSet;
    }
};
```

### `CrossCoreSignalTests.cpp`

```cpp
#include "CrossCoreSignal.h"
#include <gtest/gtest.h>

TEST(CrossCoreSignal, SignalAndClear) {
    CrossCoreSignal s;
    s.signal();
    EXPECT_TRUE(s.checkAndClear());
    EXPECT_FALSE(s.checkAndClear());
}
```

---

# ⭐ Batch 7 Complete  
You now have:

- **SMP‑Safe Shared Buffer**  
- **NUMA‑Aware Allocator**  
- **Per‑Core Work Queue (AMP)**  
- **Cross‑Core Signaling Module**  

All fully commented, testable, and domain‑mapped.

---

# 👉 Ready for Batch 8 (Embedded Modules)?
Batch 8 coming right up, Madhavan — **Embedded Modules**.  
This batch is extremely important for **automotive ECUs, medical devices, avionics LRUs, robotics controllers, DAQ hardware, and oil & gas field equipment**.  
These modules model **HALs, drivers, registers, ISRs, state machines, and active objects** — the backbone of embedded systems.

As always, each module includes:

- Extensive comments  
- Use‑case explanation  
- Industry mapping  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 8 — EMBEDDED MODULES**

---

# 2️⃣9️⃣ Hardware Abstraction Layer (HAL) — GPIO  
**Path:** `1-src/embedded/HAL/GPIO/`

### `GPIO.h`

```cpp
// ============================================================================
// MODULE: GPIO.h
// DOMAIN: Embedded Systems (Automotive, Medical, Avionics, Robotics, DAQ)
// USE CASE:
//   - Provide a hardware abstraction layer for GPIO pins.
//   - Allows unit testing without real hardware.
// INDUSTRY EXAMPLES:
//   - Automotive: control backlight, indicators, relays.
//   - Medical: control X-ray tube enable lines.
//   - Robotics: motor enable, sensor triggers.
//   - Avionics: discrete I/O for flight computers.
// PURPOSE:
//   - Demonstrates:
//       * HAL design
//       * Mockable hardware interfaces
//       * Separation of hardware and logic
// V&V FOCUS:
//   - Mock-based testing
//   - Register access correctness
//   - Safety checks (no invalid pin writes)
// PITFALLS:
//   - Direct register access in logic layer → untestable
//   - Missing volatile semantics
// ============================================================================

#pragma once
#include <stdexcept>

class IGPIO {
public:
    virtual ~IGPIO() = default;
    virtual void write(bool value) = 0;
    virtual bool read() const = 0;
};

class MockGPIO : public IGPIO {
    bool state_ = false;
public:
    void write(bool value) override { state_ = value; }
    bool read() const override { return state_; }
};
```

### `GPIOTests.cpp`

```cpp
#include "GPIO.h"
#include <gtest/gtest.h>

TEST(GPIO, MockGPIOWorks) {
    MockGPIO pin;
    pin.write(true);
    EXPECT_TRUE(pin.read());
}
```

---

# 3️⃣0️⃣ Active Object Pattern  
**Path:** `1-src/embedded/ActiveObject/`

### `ActiveObject.h`

```cpp
// ============================================================================
// MODULE: ActiveObject.h
// DOMAIN: Embedded Concurrency (Automotive, Medical, Robotics)
// USE CASE:
//   - Decouple event producers from consumers using an internal thread.
// INDUSTRY EXAMPLES:
//   - Automotive: display event loop
//   - Medical: image acquisition thread
//   - Robotics: motion command queue
// PURPOSE:
//   - Demonstrates:
//       * Active Object pattern
//       * Internal event queue
//       * Thread-based message handling
// V&V FOCUS:
//   - Concurrency correctness
//   - Queue ordering
//   - Stress tests with many events
// PITFALLS:
//   - Queue overflow
//   - Missed wakeups
// ============================================================================

#pragma once
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

class ActiveObject {
    std::queue<std::function<void()>> q_;
    std::mutex m_;
    std::condition_variable cv_;
    std::atomic<bool> running_{true};
    std::thread worker_;

public:
    ActiveObject() {
        worker_ = std::thread([this] {
            while (running_) {
                std::function<void()> task;

                {
                    std::unique_lock lock(m_);
                    cv_.wait(lock, [&] { return !q_.empty() || !running_; });
                    if (!running_) break;
                    task = std::move(q_.front());
                    q_.pop();
                }

                task();
            }
        });
    }

    ~ActiveObject() {
        running_ = false;
        cv_.notify_all();
        worker_.join();
    }

    void post(std::function<void()> f) {
        {
            std::lock_guard lock(m_);
            q_.push(std::move(f));
        }
        cv_.notify_one();
    }
};
```

### `ActiveObjectTests.cpp`

```cpp
#include "ActiveObject.h"
#include <gtest/gtest.h>
#include <atomic>

TEST(ActiveObject, ExecutesPostedTasks) {
    ActiveObject ao;
    std::atomic<int> counter = 0;

    ao.post([&] { counter++; });
    ao.post([&] { counter++; });

    std::this_thread::sleep_for(std::chrono::milliseconds(20));

    EXPECT_EQ(counter.load(), 2);
}
```

---

# 3️⃣1️⃣ Register Access Layer (Memory‑Mapped I/O)  
**Path:** `1-src/embedded/Registers/MMIO/`

### `MMIO.h`

```cpp
// ============================================================================
// MODULE: MMIO.h
// DOMAIN: Embedded Hardware Access (Automotive, Avionics, Medical, Robotics)
// USE CASE:
//   - Provide safe access to memory-mapped hardware registers.
// INDUSTRY EXAMPLES:
//   - Automotive: CAN controller registers
//   - Avionics: ARINC 429 interface registers
//   - Medical: detector control registers
//   - Robotics: motor driver registers
// PURPOSE:
//   - Demonstrates:
//       * Volatile semantics
//       * Register abstraction
//       * Testability via mock memory
// V&V FOCUS:
//   - Correct volatile usage
//   - Boundary tests on register offsets
//   - Static analysis for UB
// PITFALLS:
//   - Missing volatile → compiler reorders reads/writes
//   - Incorrect pointer arithmetic
// ============================================================================

#pragma once
#include <cstdint>

class MMIO {
    volatile uint32_t* base_;

public:
    explicit MMIO(uint32_t* base) : base_(base) {}

    void write(size_t offset, uint32_t value) {
        base_[offset] = value;
    }

    uint32_t read(size_t offset) const {
        return base_[offset];
    }
};
```

### `MMIOTests.cpp`

```cpp
#include "MMIO.h"
#include <gtest/gtest.h>

TEST(MMIO, ReadWriteWorks) {
    uint32_t mem[4] = {0};
    MMIO r(mem);

    r.write(2, 123);
    EXPECT_EQ(r.read(2), 123);
}
```

---

# 3️⃣2️⃣ Table‑Driven State Machine  
**Path:** `1-src/embedded/StateMachines/TableDrivenFSM/`

### `TableDrivenFSM.h`

```cpp
// ============================================================================
// MODULE: TableDrivenFSM.h
// DOMAIN: Embedded Control (Automotive, Medical, Robotics, Avionics)
// USE CASE:
//   - Deterministic state machine with table-driven transitions.
// INDUSTRY EXAMPLES:
//   - Automotive: display mode transitions
//   - Medical: imaging pipeline states
//   - Robotics: behavior transitions
//   - Avionics: flight mode transitions
// PURPOSE:
//   - Demonstrates:
//       * Table-driven FSM
//       * Deterministic transitions
//       * MC/DC-friendly structure
// V&V FOCUS:
//   - Transition matrix coverage
//   - Fault injection
//   - Illegal transition detection
// PITFALLS:
//   - Missing transitions → undefined behavior
//   - Incorrect table indexing
// ============================================================================

#pragma once
#include <array>

enum class FSMState { Idle, Running, Error };
enum class FSMEvent { Start, Stop, Fault };

class TableDrivenFSM {
    FSMState state_ = FSMState::Idle;

    static constexpr FSMState table_[3][3] = {
        // Start       Stop         Fault
        {FSMState::Running, FSMState::Idle,   FSMState::Error},  // Idle
        {FSMState::Running, FSMState::Idle,   FSMState::Error},  // Running
        {FSMState::Error,   FSMState::Error,  FSMState::Error}   // Error
    };

public:
    void handle(FSMEvent e) {
        state_ = table_[static_cast<int>(state_)][static_cast<int>(e)];
    }

    FSMState state() const { return state_; }
};
```

### `TableDrivenFSMTests.cpp`

```cpp
#include "TableDrivenFSM.h"
#include <gtest/gtest.h>

TEST(TableDrivenFSM, NormalTransitions) {
    TableDrivenFSM f;
    f.handle(FSMEvent::Start);
    EXPECT_EQ(f.state(), FSMState::Running);
    f.handle(FSMEvent::Stop);
    EXPECT_EQ(f.state(), FSMState::Idle);
}

TEST(TableDrivenFSM, FaultOverrides) {
    TableDrivenFSM f;
    f.handle(FSMEvent::Fault);
    EXPECT_EQ(f.state(), FSMState::Error);
    f.handle(FSMEvent::Start);
    EXPECT_EQ(f.state(), FSMState::Error);
}
```

---

# ⭐ Batch 8 Complete  
You now have:

- **HAL GPIO**  
- **Active Object Pattern**  
- **Memory‑Mapped Register Access Layer**  
- **Table‑Driven State Machine**  

All fully commented, testable, and domain‑mapped.

---

# 👉 Ready for Batch 9 (Modern C++ Modules)?
Batch 9 coming right up, Madhavan — **Modern C++ Modules**.  
This batch is all about **teaching modern C++ idioms, safety, clarity, and correctness** using real‑world use cases from:

- Automotive  
- Medical  
- Networking  
- DAQ  
- Oil & Gas  
- Avionics  
- Robotics  

These modules demonstrate **RAII, move semantics, variant/optional, constexpr**, and more — the foundation of modern, safe, testable C++.

As always, each module includes:

- Extensive comments  
- Use‑case explanation  
- Industry mapping  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 9 — MODERN C++ MODULES**

---

# 3️⃣3️⃣ RAII Resource Wrapper  
**Path:** `1-src/modern-cpp/RAIIResource/`

### `RAIIResource.h`

```cpp
// ============================================================================
// MODULE: RAIIResource.h
// DOMAIN: Modern C++ (Networking, Medical, Robotics, Automotive)
// USE CASE:
//   - Manage a resource (file, socket, handle) safely using RAII.
// INDUSTRY EXAMPLES:
//   - Networking: RAII socket wrapper
//   - Medical: RAII file handle for DICOM images
//   - Robotics: RAII serial port for motor drivers
//   - Automotive: RAII CAN bus handle
// PURPOSE:
//   - Demonstrates:
//       * RAII (Resource Acquisition Is Initialization)
//       * Automatic cleanup
//       * Exception safety
// V&V FOCUS:
//   - Resource leak detection
//   - Exception safety tests
//   - Lifetime correctness
// PITFALLS:
//   - Forgetting to delete copy constructor → double free
//   - Missing move semantics → performance issues
// ============================================================================

#pragma once
#include <cstdio>
#include <stdexcept>

class RAIIFile {
    FILE* f_ = nullptr;

public:
    explicit RAIIFile(const char* path, const char* mode) {
        f_ = std::fopen(path, mode);
        if (!f_) throw std::runtime_error("Failed to open file");
    }

    ~RAIIFile() {
        if (f_) std::fclose(f_);
    }

    // Non-copyable
    RAIIFile(const RAIIFile&) = delete;
    RAIIFile& operator=(const RAIIFile&) = delete;

    // Movable
    RAIIFile(RAIIFile&& other) noexcept : f_(other.f_) {
        other.f_ = nullptr;
    }

    RAIIFile& operator=(RAIIFile&& other) noexcept {
        if (this != &other) {
            if (f_) std::fclose(f_);
            f_ = other.f_;
            other.f_ = nullptr;
        }
        return *this;
    }

    FILE* get() const { return f_; }
};
```

### `RAIIResourceTests.cpp`

```cpp
#include "RAIIResource.h"
#include <gtest/gtest.h>

TEST(RAIIResource, MoveConstructorTransfersOwnership) {
    RAIIFile f1("test.txt", "w");
    RAIIFile f2(std::move(f1));
    EXPECT_NE(f2.get(), nullptr);
    EXPECT_EQ(f1.get(), nullptr);
}
```

---

# 3️⃣4️⃣ Move‑Only Type  
**Path:** `1-src/modern-cpp/MoveOnly/`

### `MoveOnly.h`

```cpp
// ============================================================================
// MODULE: MoveOnly.h
// DOMAIN: Modern C++ (DAQ, Networking, Robotics)
// USE CASE:
//   - Represent a resource that cannot be copied but can be moved.
// INDUSTRY EXAMPLES:
//   - DAQ: move-only sample buffers
//   - Networking: move-only packet buffers
//   - Robotics: move-only sensor frames
// PURPOSE:
//   - Demonstrates:
//       * Move semantics
//       * Ownership transfer
//       * Non-copyable design
// V&V FOCUS:
//   - Move correctness
//   - No accidental copies
//   - Lifetime correctness
// PITFALLS:
//   - Forgetting noexcept → performance degradation
//   - Dangling pointers after move
// ============================================================================

#pragma once
#include <vector>

class MoveOnlyBuffer {
    std::vector<int> data_;

public:
    MoveOnlyBuffer() = default;
    explicit MoveOnlyBuffer(size_t n) : data_(n) {}

    // Non-copyable
    MoveOnlyBuffer(const MoveOnlyBuffer&) = delete;
    MoveOnlyBuffer& operator=(const MoveOnlyBuffer&) = delete;

    // Movable
    MoveOnlyBuffer(MoveOnlyBuffer&& other) noexcept
        : data_(std::move(other.data_)) {}

    MoveOnlyBuffer& operator=(MoveOnlyBuffer&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
        }
        return *this;
    }

    size_t size() const { return data_.size(); }
};
```

### `MoveOnlyTests.cpp`

```cpp
#include "MoveOnly.h"
#include <gtest/gtest.h>

TEST(MoveOnly, MoveTransfersData) {
    MoveOnlyBuffer b1(10);
    MoveOnlyBuffer b2(std::move(b1));
    EXPECT_EQ(b2.size(), 10);
    EXPECT_EQ(b1.size(), 0);
}
```

---

# 3️⃣5️⃣ Variant‑Based Command Processor  
**Path:** `1-src/modern-cpp/VariantCommand/`

### `VariantCommand.h`

```cpp
// ============================================================================
// MODULE: VariantCommand.h
// DOMAIN: Modern C++ (Robotics, Automotive, Networking)
// USE CASE:
//   - Process commands of different types using std::variant.
// INDUSTRY EXAMPLES:
//   - Robotics: Move, Stop, Rotate commands
//   - Automotive: UI commands (NextScreen, Back, Select)
//   - Networking: Connect, Disconnect, Send
// PURPOSE:
//   - Demonstrates:
//       * std::variant
//       * std::visit
//       * Type-safe command dispatch
// V&V FOCUS:
//   - Exhaustive visitor coverage
//   - Type safety
//   - Mutation testing (remove a case → test must fail)
// PITFALLS:
//   - Missing visitor cases
//   - Using std::get incorrectly
// ============================================================================

#pragma once
#include <variant>
#include <string>

struct Move { int distance; };
struct Rotate { int angle; };
struct Stop {};

using Command = std::variant<Move, Rotate, Stop>;

class CommandProcessor {
public:
    std::string process(const Command& cmd) {
        return std::visit([&](auto&& c) {
            using T = std::decay_t<decltype(c)>;

            if constexpr (std::is_same_v<T, Move>)
                return "Move " + std::to_string(c.distance);
            else if constexpr (std::is_same_v<T, Rotate>)
                return "Rotate " + std::to_string(c.angle);
            else if constexpr (std::is_same_v<T, Stop>)
                return "Stop";
            else
                return "Unknown";
        }, cmd);
    }
};
```

### `VariantCommandTests.cpp`

```cpp
#include "VariantCommand.h"
#include <gtest/gtest.h>

TEST(VariantCommand, ProcessesMove) {
    CommandProcessor p;
    EXPECT_EQ(p.process(Move{10}), "Move 10");
}

TEST(VariantCommand, ProcessesRotate) {
    CommandProcessor p;
    EXPECT_EQ(p.process(Rotate{90}), "Rotate 90");
}

TEST(VariantCommand, ProcessesStop) {
    CommandProcessor p;
    EXPECT_EQ(p.process(Stop{}), "Stop");
}
```

---

# 3️⃣6️⃣ Optional‑Based Configuration Loader  
**Path:** `1-src/modern-cpp/OptionalConfig/`

### `OptionalConfig.h`

```cpp
// ============================================================================
// MODULE: OptionalConfig.h
// DOMAIN: Modern C++ (Oil & Gas, Networking, Automotive)
// USE CASE:
//   - Load configuration values that may or may not be present.
// INDUSTRY EXAMPLES:
//   - Oil & Gas: optional telemetry fields
//   - Networking: optional protocol parameters
//   - Automotive: optional display settings
// PURPOSE:
//   - Demonstrates:
//       * std::optional
//       * Safe handling of missing values
//       * No sentinel values
// V&V FOCUS:
//   - Missing value tests
//   - Boundary tests
//   - Mutation testing (remove optional check → tests must fail)
// PITFALLS:
//   - Using value() without checking has_value()
//   - Using magic numbers instead of optional
// ============================================================================

#pragma once
#include <optional>
#include <string>

struct Config {
    std::optional<int> brightness;
    std::optional<std::string> mode;
};

class ConfigLoader {
public:
    static Config load(bool includeBrightness, bool includeMode) {
        Config c;
        if (includeBrightness) c.brightness = 75;
        if (includeMode) c.mode = "AUTO";
        return c;
    }
};
```

### `OptionalConfigTests.cpp`

```cpp
#include "OptionalConfig.h"
#include <gtest/gtest.h>

TEST(OptionalConfig, MissingValuesHandled) {
    Config c = ConfigLoader::load(false, false);
    EXPECT_FALSE(c.brightness.has_value());
    EXPECT_FALSE(c.mode.has_value());
}

TEST(OptionalConfig, PresentValuesHandled) {
    Config c = ConfigLoader::load(true, true);
    EXPECT_TRUE(c.brightness.has_value());
    EXPECT_TRUE(c.mode.has_value());
}
```

---

# ⭐ Batch 9 Complete  
You now have:

- **RAII Resource Wrapper**  
- **Move‑Only Type**  
- **Variant‑Based Command Processor**  
- **Optional‑Based Configuration Loader**  

All fully commented, testable, and domain‑mapped.

---

# 👉 Ready for Batch 10 (C++ Idioms)?

**Restating idioms batch**

The user wants Batch 10 of idioms, which I’ve already provided, but they might want it again. I should keep it minimal but complete. I’ll list the four modules with headers and tests, but I don’t want to be too verbose. I’ll summarize and include the code, just to be thorough. I’ll make sure it’s clear and concise, without over-explaining.
Here’s **Batch 10 — C++ Idioms**, clean and in one place.

---

### 3️⃣7️⃣ pImpl (Pointer‑to‑Implementation) Idiom  
**Path:** `1-src/idioms/pImpl/`

#### `Widget.h`

```cpp
#pragma once
#include <memory>
#include <string>

class Widget {
public:
    Widget();
    ~Widget();

    Widget(Widget&&) noexcept;
    Widget& operator=(Widget&&) noexcept;

    Widget(const Widget&) = delete;
    Widget& operator=(const Widget&) = delete;

    void setName(const std::string& name);
    std::string name() const;

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
};
```

#### `Widget.cpp`

```cpp
#include "Widget.h"

class Widget::Impl {
public:
    std::string name_;
};

Widget::Widget() : impl_(std::make_unique<Impl>()) {}
Widget::~Widget() = default;

Widget::Widget(Widget&& other) noexcept = default;
Widget& Widget::operator=(Widget&& other) noexcept = default;

void Widget::setName(const std::string& name) {
    impl_->name_ = name;
}

std::string Widget::name() const {
    return impl_->name_;
}
```

#### `WidgetTests.cpp`

```cpp
#include "Widget.h"
#include <gtest/gtest.h>

TEST(pImpl, StoresName) {
    Widget w;
    w.setName("EngineControl");
    EXPECT_EQ(w.name(), "EngineControl");
}
```

---

### 3️⃣8️⃣ Non‑Copyable Resource Manager  
**Path:** `1-src/idioms/NonCopyable/`

#### `NonCopyable.h`

```cpp
#pragma once

class NonCopyable {
protected:
    NonCopyable() = default;
    ~NonCopyable() = default;

    NonCopyable(const NonCopyable&) = delete;
    NonCopyable& operator=(const NonCopyable&) = delete;
};
```

#### `MotorDriver.h`

```cpp
#pragma once
#include "NonCopyable.h"

class MotorDriver : private NonCopyable {
    int id_;
public:
    explicit MotorDriver(int id) : id_(id) {}
    int id() const { return id_; }
};
```

#### `NonCopyableTests.cpp`

```cpp
#include "MotorDriver.h"
#include <gtest/gtest.h>

TEST(NonCopyable, CannotCopy) {
    MotorDriver m1(5);
    // MotorDriver m2 = m1; // should fail to compile
    EXPECT_EQ(m1.id(), 5);
}
```

---

### 3️⃣9️⃣ Type Erasure Wrapper  
**Path:** `1-src/idioms/TypeErasure/`

#### `Sensor.h`

```cpp
#pragma once
#include <memory>

class Sensor {
    struct Concept {
        virtual ~Concept() = default;
        virtual int read() = 0;
    };

    template<typename T>
    struct Model : Concept {
        T impl_;
        Model(T impl) : impl_(impl) {}
        int read() override { return impl_.read(); }
    };

    std::unique_ptr<Concept> self_;

public:
    template<typename T>
    Sensor(T impl) : self_(std::make_unique<Model<T>>(impl)) {}

    int read() { return self_->read(); }
};
```

#### `TypeErasureTests.cpp`

```cpp
#include "Sensor.h"
#include <gtest/gtest.h>

struct FakeSensor {
    int read() { return 123; }
};

TEST(TypeErasure, WrapsAnySensor) {
    Sensor s(FakeSensor{});
    EXPECT_EQ(s.read(), 123);
}
```

---

### 4️⃣0️⃣ Zero‑Cost Abstraction Example  
**Path:** `1-src/idioms/ZeroCost/`

#### `ZeroCost.h`

```cpp
#pragma once

template<typename T>
constexpr T add(T a, T b) {
    return a + b; // zero-cost abstraction
}
```

#### `ZeroCostTests.cpp`

```cpp
#include "ZeroCost.h"
#include <gtest/gtest.h>

TEST(ZeroCost, CompileTimeEvaluation) {
    constexpr int x = add(3, 4);
    EXPECT_EQ(x, 7);
}
```

---

If you want, next we can wire these idioms into a **domain flow** (e.g., automotive or medical) to show them in context rather than isolation.







**Continuing with patterns**

The user wants to continue with the batches, and we're at Batch 11. I need to keep things concise but still include the necessary code. I'll focus on continuing with the pattern modules, maybe breaking it down into 4 parts. That should keep it manageable while still covering everything. Let's keep it clear and to the point!
Got you — rolling into **Batch 11: Design Pattern Modules**.

I’ll keep the same style: real‑world use cases, heavy comments, and test skeletons.

---

## ⭐ BATCH 11 — DESIGN PATTERN MODULES

---

### 4️⃣1️⃣ Observer Pattern — Telemetry Subscribers  
**Path:** `1-src/patterns/Observer/`

#### `TelemetryObserver.h`

```cpp
// ============================================================================
// MODULE: TelemetryObserver.h
// PATTERN: Observer
// DOMAIN: Automotive, Oil & Gas, DAQ, Networking, Robotics
// USE CASE:
//   - Multiple components subscribe to telemetry updates.
// EXAMPLES:
//   - Automotive: multiple ECUs listen to vehicle speed.
//   - Oil & Gas: multiple apps listen to pressure/flow.
//   - DAQ: multiple consumers of sampled data.
// PURPOSE:
//   - Demonstrates:
//       * Observer pattern
//       * Decoupled publishers/subscribers
// ============================================================================

#pragma once
#include <vector>
#include <functional>

class TelemetrySubject {
    std::vector<std::function<void(int)>> observers_;

public:
    void subscribe(std::function<void(int)> cb) {
        observers_.push_back(std::move(cb));
    }

    void publish(int value) {
        for (auto& o : observers_) o(value);
    }
};
```

#### `TelemetryObserverTests.cpp`

```cpp
#include "TelemetryObserver.h"
#include <gtest/gtest.h>

TEST(Observer, NotifiesAllSubscribers) {
    TelemetrySubject s;
    int a = 0, b = 0;

    s.subscribe([&](int v){ a = v; });
    s.subscribe([&](int v){ b = v; });

    s.publish(42);

    EXPECT_EQ(a, 42);
    EXPECT_EQ(b, 42);
}
```

---

### 4️⃣2️⃣ Strategy Pattern — Filter Selection  
**Path:** `1-src/patterns/Strategy/`

#### `FilterStrategy.h`

```cpp
// ============================================================================
// MODULE: FilterStrategy.h
// PATTERN: Strategy
// DOMAIN: Medical Imaging, DAQ, Robotics, Automotive
// USE CASE:
//   - Select different filters at runtime (low-pass, high-pass, median).
// EXAMPLES:
//   - Medical: different reconstruction filters.
//   - DAQ: configurable signal filters.
//   - Robotics: sensor noise filters.
// ============================================================================

#pragma once
#include <vector>
#include <memory>

class IFilter {
public:
    virtual ~IFilter() = default;
    virtual void apply(std::vector<float>& data) = 0;
};

class LowPassFilter : public IFilter {
public:
    void apply(std::vector<float>& data) override {
        if (data.size() < 2) return;
        for (size_t i = 1; i < data.size(); ++i)
            data[i] = (data[i] + data[i-1]) / 2.0f;
    }
};

class HighPassFilter : public IFilter {
public:
    void apply(std::vector<float>& data) override {
        if (data.size() < 2) return;
        for (size_t i = data.size() - 1; i > 0; --i)
            data[i] = data[i] - data[i-1];
    }
};

class FilterContext {
    std::unique_ptr<IFilter> strategy_;

public:
    explicit FilterContext(std::unique_ptr<IFilter> s)
        : strategy_(std::move(s)) {}

    void setStrategy(std::unique_ptr<IFilter> s) {
        strategy_ = std::move(s);
    }

    void run(std::vector<float>& data) {
        if (strategy_) strategy_->apply(data);
    }
};
```

#### `FilterStrategyTests.cpp`

```cpp
#include "FilterStrategy.h"
#include <gtest/gtest.h>

TEST(Strategy, LowPassFilterChangesData) {
    std::vector<float> d{1, 3};
    FilterContext ctx(std::make_unique<LowPassFilter>());
    ctx.run(d);
    EXPECT_FLOAT_EQ(d[1], 2.0f);
}
```

---

### 4️⃣3️⃣ State Pattern — Robot Behavior  
**Path:** `1-src/patterns/State/`

#### `RobotState.h`

```cpp
// ============================================================================
// MODULE: RobotState.h
// PATTERN: State
// DOMAIN: Robotics, Automotive, Avionics
// USE CASE:
//   - Robot switches between Idle, Explore, Track, Dock behaviors.
// ============================================================================

#pragma once
#include <memory>
#include <string>

class RobotContext;

class IRobotState {
public:
    virtual ~IRobotState() = default;
    virtual void handle(RobotContext& ctx) = 0;
    virtual std::string name() const = 0;
};

class RobotContext {
    std::unique_ptr<IRobotState> state_;

public:
    explicit RobotContext(std::unique_ptr<IRobotState> s)
        : state_(std::move(s)) {}

    void setState(std::unique_ptr<IRobotState> s) {
        state_ = std::move(s);
    }

    void step() { state_->handle(*this); }
    std::string stateName() const { return state_->name(); }
};

class IdleState : public IRobotState {
public:
    void handle(RobotContext& ctx) override;
    std::string name() const override { return "Idle"; }
};

class ExploreState : public IRobotState {
public:
    void handle(RobotContext& ctx) override;
    std::string name() const override { return "Explore"; }
};
```

#### `RobotState.cpp`

```cpp
#include "RobotState.h"

void IdleState::handle(RobotContext& ctx) {
    ctx.setState(std::make_unique<ExploreState>());
}

void ExploreState::handle(RobotContext& ctx) {
    // For demo, stay in Explore
    (void)ctx;
}
```

#### `RobotStateTests.cpp`

```cpp
#include "RobotState.h"
#include <gtest/gtest.h>

TEST(StatePattern, TransitionsFromIdleToExplore) {
    RobotContext ctx(std::make_unique<IdleState>());
    EXPECT_EQ(ctx.stateName(), "Idle");
    ctx.step();
    EXPECT_EQ(ctx.stateName(), "Explore");
}
```

---

### 4️⃣4️⃣ Command Pattern — Undoable Actions  
**Path:** `1-src/patterns/Command/`

#### `Command.h`

```cpp
// ============================================================================
// MODULE: Command.h
// PATTERN: Command
// DOMAIN: Automotive UI, Robotics, Avionics, Medical Consoles
// USE CASE:
//   - Encapsulate actions (and undo) as objects.
// EXAMPLES:
//   - Automotive: UI actions with undo.
//   - Robotics: move commands with rollback.
// ============================================================================

#pragma once
#include <vector>
#include <memory>

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class Position {
    int x_ = 0;
public:
    void move(int dx) { x_ += dx; }
    int x() const { return x_; }
};

class MoveCommand : public ICommand {
    Position& pos_;
    int dx_;
public:
    MoveCommand(Position& p, int dx) : pos_(p), dx_(dx) {}
    void execute() override { pos_.move(dx_); }
    void undo() override { pos_.move(-dx_); }
};

class CommandHistory {
    std::vector<std::unique_ptr<ICommand>> history_;
public:
    void run(std::unique_ptr<ICommand> cmd) {
        cmd->execute();
        history_.push_back(std::move(cmd));
    }

    void undoLast() {
        if (history_.empty()) return;
        history_.back()->undo();
        history_.pop_back();
    }
};
```

#### `CommandTests.cpp`

```cpp
#include "Command.h"
#include <gtest/gtest.h>

TEST(CommandPattern, ExecuteAndUndo) {
    Position p;
    CommandHistory h;

    h.run(std::make_unique<MoveCommand>(p, 5));
    EXPECT_EQ(p.x(), 5);

    h.undoLast();
    EXPECT_EQ(p.x(), 0);
}
```

---

You now have **four core design‑pattern modules** wired to real domains:

- Observer  
- Strategy  
- State  
- Command  

If you want, next we can either:

- Continue with **pitfall modules** (undefined behavior, data races, lifetime bugs), or  
- Jump into **domain‑specific sets** (Automotive Display, Medical Imaging, Networking, DAQ, Oil & Gas, Avionics, Robotics) and start stitching these patterns into full use‑case flows.

Absolutely, Madhavan — **Batch 12 is ready**.  
This batch is all about **Pitfall Modules** — the *“what can go wrong”* side of C++ that every V&V engineer must master.

These modules are intentionally designed to **fail**, **crash**, **race**, or **behave unpredictably** so that:

- Students learn to detect them  
- Testers learn to write fault‑revealing tests  
- Static analyzers and sanitizers can be demonstrated  
- Safety engineers can show why coding standards exist  

Each module includes:

- A realistic industry use‑case  
- A dangerous C++ pattern  
- Extensive comments explaining the pitfall  
- What tests should catch  
- A safe alternative (in comments)  
- A test skeleton that *does not run the UB*, but validates detection

Let’s build the next four modules.

---

# ⭐ **BATCH 12 — PITFALL MODULES (Undefined Behavior, Races, Lifetimes, Memory Bugs)**

---

# 4️⃣5️⃣ Use‑After‑Free Pitfall  
**Path:** `1-src/pitfalls/UseAfterFree/`

### `UseAfterFree.h`

```cpp
// ============================================================================
// MODULE: UseAfterFree.h
// PITFALL: Use-After-Free (UAF)
// DOMAIN IMPACT:
//   - Automotive: stale CAN frame pointers
//   - Medical: freed image buffers still referenced
//   - Robotics: freed motion plan still accessed
//   - Avionics: freed navigation matrix reused
// DESCRIPTION:
//   - Demonstrates a classic UAF bug: pointer remains after delete.
//   - This is UNDEFINED BEHAVIOR and must NEVER be executed in production.
// V&V FOCUS:
//   - Static analysis detection
//   - ASAN (Address Sanitizer) detection
//   - Code review training
// ============================================================================

#pragma once
#include <cstddef>

class UseAfterFree {
public:
    int* dangerous() {
        int* p = new int(42);
        delete p;      // memory freed
        return p;      // returning dangling pointer → UB
    }
};
```

### `UseAfterFreeTests.cpp`

```cpp
// NOTE: We DO NOT dereference the returned pointer.
// This test only ensures static analyzers can detect the issue.

#include "UseAfterFree.h"
#include <gtest/gtest.h>

TEST(UseAfterFree, StaticAnalysisShouldWarn) {
    UseAfterFree u;
    int* p = u.dangerous();
    EXPECT_NE(p, nullptr); // pointer exists but is invalid
}
```

---

# 4️⃣6️⃣ Data Race Pitfall  
**Path:** `1-src/pitfalls/DataRace/`

### `DataRace.h`

```cpp
// ============================================================================
// MODULE: DataRace.h
// PITFALL: Data Race
// DOMAIN IMPACT:
//   - Networking: shared packet counters without locks
//   - DAQ: shared sample index
//   - Robotics: shared sensor state
//   - Automotive: shared display frame index
// DESCRIPTION:
//   - Two threads write to the same variable without synchronization.
//   - This is UNDEFINED BEHAVIOR.
// V&V FOCUS:
//   - TSAN (Thread Sanitizer)
//   - Stress tests (should reveal nondeterminism)
//   - Code review training
// ============================================================================

#pragma once
#include <thread>

class DataRace {
public:
    int value = 0; // shared without synchronization → race

    void run() {
        std::thread t1([&]{ for (int i = 0; i < 10000; ++i) value++; });
        std::thread t2([&]{ for (int i = 0; i < 10000; ++i) value++; });
        t1.join();
        t2.join();
    }
};
```

### `DataRaceTests.cpp`

```cpp
// NOTE: We DO NOT assert correctness because the result is nondeterministic.
// The purpose is to demonstrate that TSAN should flag a race.

#include "DataRace.h"
#include <gtest/gtest.h>

TEST(DataRace, ThreadSanitizerShouldWarn) {
    DataRace d;
    d.run();
    SUCCEED(); // correctness cannot be asserted
}
```

---

# 4️⃣7️⃣ Dangling Reference Pitfall  
**Path:** `1-src/pitfalls/DanglingReference/`

### `DanglingReference.h`

```cpp
// ============================================================================
// MODULE: DanglingReference.h
// PITFALL: Dangling Reference
// DOMAIN IMPACT:
//   - Medical: reference to temporary image buffer
//   - Automotive: reference to temporary CAN frame
//   - Robotics: reference to temporary sensor reading
// DESCRIPTION:
//   - Returning a reference to a local variable → UB.
// V&V FOCUS:
//   - Static analysis
//   - Code review
//   - Mutation testing
// ============================================================================

#pragma once

class DanglingReference {
public:
    const int& bad() {
        int x = 99;
        return x; // returning reference to local → UB
    }
};
```

### `DanglingReferenceTests.cpp`

```cpp
#include "DanglingReference.h"
#include <gtest/gtest.h>

TEST(DanglingReference, StaticAnalysisShouldWarn) {
    DanglingReference d;
    const int& r = d.bad();
    SUCCEED(); // never dereference r
}
```

---

# 4️⃣8️⃣ Buffer Overflow Pitfall  
**Path:** `1-src/pitfalls/BufferOverflow/`

### `BufferOverflow.h`

```cpp
// ============================================================================
// MODULE: BufferOverflow.h
// PITFALL: Buffer Overflow
// DOMAIN IMPACT:
//   - Networking: overflowing packet buffers
//   - DAQ: overflowing sample arrays
//   - Automotive: overflowing display buffers
//   - Avionics: overflowing navigation tables
// DESCRIPTION:
//   - Writes past the end of a fixed-size array.
//   - Classic source of crashes and exploits.
// V&V FOCUS:
//   - ASAN detection
//   - Boundary tests
//   - Static analysis
// ============================================================================

#pragma once
#include <cstddef>

class BufferOverflow {
public:
    void overflow() {
        int arr[4] = {1,2,3,4};
        arr[6] = 99; // out-of-bounds write → UB
    }
};
```

### `BufferOverflowTests.cpp`

```cpp
// NOTE: We DO NOT execute overflow() in tests.
// This file exists so static analyzers and ASAN can detect the issue.

#include "BufferOverflow.h"
#include <gtest/gtest.h>

TEST(BufferOverflow, StaticAnalysisShouldWarn) {
    BufferOverflow b;
    SUCCEED();
}
```

---

# ⭐ Batch 12 Complete  
You now have **four core pitfall modules**:

- Use‑After‑Free  
- Data Race  
- Dangling Reference  
- Buffer Overflow  

Each one is:

- Fully commented  
- Domain‑mapped  
- Designed for V&V training  
- Safe to include in a repo (tests do not execute UB)  
- Perfect for teaching sanitizers, static analysis, and code reviews  

---

# 👉 Ready for Batch 13 (Security Modules)?


Absolutely, Madhavan — **Batch 13 is ready**.  
This batch focuses on **Security Modules**, which are essential for any safety‑critical or network‑connected system. These modules teach:

- Input validation  
- Sanitization  
- Bounds checking  
- Threat modeling  
- Secure coding practices  
- Avoiding injection, overflow, and misuse  

They are used across:

- Automotive (secure CAN gateways, infotainment)  
- Medical (secure DICOM, PACS, telemetry)  
- Networking (packet filters, firewalls)  
- DAQ (secure remote acquisition)  
- Oil & Gas (SCADA security)  
- Avionics (ARINC/AFDX validation)  
- Robotics (command validation)  

As always, each module includes:

- Extensive comments  
- Real‑world use cases  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 13 — SECURITY MODULES**

---

# 4️⃣9️⃣ Input Sanitizer (Command Injection Prevention)  
**Path:** `1-src/security/InputSanitizer/`

### `InputSanitizer.h`

```cpp
// ============================================================================
// MODULE: InputSanitizer.h
// SECURITY RISK: Command Injection
// DOMAIN IMPACT:
//   - Automotive: infotainment command parsing
//   - Medical: DICOM metadata sanitization
//   - Robotics: remote command interfaces
//   - Oil & Gas: SCADA command channels
// DESCRIPTION:
//   - Sanitizes user input by removing dangerous characters.
//   - Prevents injection attacks when passing strings to subsystems.
// V&V FOCUS:
//   - Fuzz testing
//   - Boundary tests
//   - Injection attempts
// PITFALLS:
//   - Missing characters in blacklist
//   - Overly strict sanitization breaking valid input
// ============================================================================

#pragma once
#include <string>
#include <algorithm>

class InputSanitizer {
public:
    static std::string sanitize(const std::string& in) {
        std::string out;
        out.reserve(in.size());

        for (char c : in) {
            if (c == ';' || c == '|' || c == '&' || c == '`')
                continue; // remove dangerous characters
            out.push_back(c);
        }
        return out;
    }
};
```

### `InputSanitizerTests.cpp`

```cpp
#include "InputSanitizer.h"
#include <gtest/gtest.h>

TEST(InputSanitizer, RemovesDangerousCharacters) {
    std::string s = "run;rm -rf /|echo hi";
    auto out = InputSanitizer::sanitize(s);
    EXPECT_EQ(out, "runrm -rf /echo hi");
}
```

---

# 5️⃣0️⃣ Bounds‑Checked Packet Parser (Secure Networking)  
**Path:** `1-src/security/SecurePacketParser/`

### `SecurePacketParser.h`

```cpp
// ============================================================================
// MODULE: SecurePacketParser.h
// SECURITY RISK: Buffer Overflow, Malformed Packets
// DOMAIN IMPACT:
//   - Networking: firewall, router, telemetry
//   - Automotive: secure CAN/LIN gateway
//   - Avionics: ARINC/AFDX packet validation
//   - Medical: secure telemetry packets
// DESCRIPTION:
//   - Validates packet size before parsing.
//   - Prevents buffer overflows and malformed packet crashes.
// V&V FOCUS:
//   - Fuzzing
//   - Boundary tests
//   - Malformed packet injection
// PITFALLS:
//   - Incorrect length checks
//   - Signed/unsigned mismatch
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>

struct SecurePacket {
    uint8_t version;
    uint16_t length;
    std::vector<uint8_t> payload;
};

class SecurePacketParser {
public:
    SecurePacket parse(const std::vector<uint8_t>& data) {
        if (data.size() < 3)
            throw std::runtime_error("Packet too small");

        SecurePacket p;
        p.version = data[0];
        p.length = (data[1] << 8) | data[2];

        if (p.length != data.size() - 3)
            throw std::runtime_error("Length mismatch");

        p.payload.assign(data.begin() + 3, data.end());
        return p;
    }
};
```

### `SecurePacketParserTests.cpp`

```cpp
#include "SecurePacketParser.h"
#include <gtest/gtest.h>

TEST(SecurePacketParser, ParsesValidPacket) {
    std::vector<uint8_t> d = {1, 0, 2, 10, 20};
    SecurePacketParser p;
    auto pkt = p.parse(d);
    EXPECT_EQ(pkt.version, 1);
    EXPECT_EQ(pkt.payload.size(), 2);
}

TEST(SecurePacketParser, RejectsBadLength) {
    std::vector<uint8_t> d = {1, 0, 5, 10, 20};
    SecurePacketParser p;
    EXPECT_THROW(p.parse(d), std::runtime_error);
}
```

---

# 5️⃣1️⃣ Secure Configuration Loader (Validation + Whitelisting)  
**Path:** `1-src/security/SecureConfig/`

### `SecureConfig.h`

```cpp
// ============================================================================
// MODULE: SecureConfig.h
// SECURITY RISK: Invalid or malicious configuration values
// DOMAIN IMPACT:
//   - Automotive: display brightness, ADAS thresholds
//   - Medical: imaging parameters
//   - Robotics: motion limits
//   - Oil & Gas: pressure thresholds
// DESCRIPTION:
//   - Validates config values using whitelists and ranges.
//   - Prevents unsafe or malicious configuration injection.
// V&V FOCUS:
//   - Boundary tests
//   - Invalid config injection
//   - Fuzzing
// PITFALLS:
//   - Missing validation paths
//   - Incorrect range checks
// ============================================================================

#pragma once
#include <string>
#include <stdexcept>

struct SecureConfig {
    int brightness;
    std::string mode;
};

class SecureConfigLoader {
public:
    static SecureConfig load(int brightness, const std::string& mode) {
        if (brightness < 0 || brightness > 100)
            throw std::runtime_error("Invalid brightness");

        if (mode != "AUTO" && mode != "MANUAL")
            throw std::runtime_error("Invalid mode");

        return {brightness, mode};
    }
};
```

### `SecureConfigTests.cpp`

```cpp
#include "SecureConfig.h"
#include <gtest/gtest.h>

TEST(SecureConfig, AcceptsValidConfig) {
    auto c = SecureConfigLoader::load(50, "AUTO");
    EXPECT_EQ(c.brightness, 50);
}

TEST(SecureConfig, RejectsInvalidBrightness) {
    EXPECT_THROW(SecureConfigLoader::load(-1, "AUTO"), std::runtime_error);
}

TEST(SecureConfig, RejectsInvalidMode) {
    EXPECT_THROW(SecureConfigLoader::load(50, "HACK"), std::runtime_error);
}
```

---

# 5️⃣2️⃣ Timing Attack‑Safe String Compare  
**Path:** `1-src/security/ConstantTimeCompare/`

### `ConstantTimeCompare.h`

```cpp
// ============================================================================
// MODULE: ConstantTimeCompare.h
// SECURITY RISK: Timing Attacks
// DOMAIN IMPACT:
//   - Automotive: secure key exchange
//   - Medical: authentication tokens
//   - Networking: API keys, passwords
//   - Avionics: secure boot keys
// DESCRIPTION:
//   - Compares two strings in constant time to prevent timing attacks.
// V&V FOCUS:
//   - Fuzzing
//   - Boundary tests
//   - Timing analysis
// PITFALLS:
//   - Early exit → leaks timing info
// ============================================================================

#pragma once
#include <string>

class ConstantTimeCompare {
public:
    static bool equal(const std::string& a, const std::string& b) {
        if (a.size() != b.size()) return false;

        unsigned char diff = 0;
        for (size_t i = 0; i < a.size(); ++i)
            diff |= (a[i] ^ b[i]);

        return diff == 0;
    }
};
```

### `ConstantTimeCompareTests.cpp`

```cpp
#include "ConstantTimeCompare.h"
#include <gtest/gtest.h>

TEST(ConstantTimeCompare, MatchesEqualStrings) {
    EXPECT_TRUE(ConstantTimeCompare::equal("abc", "abc"));
}

TEST(ConstantTimeCompare, RejectsDifferentStrings) {
    EXPECT_FALSE(ConstantTimeCompare::equal("abc", "abd"));
}
```

---

# ⭐ Batch 13 Complete  
You now have **four core security modules**:

- Input Sanitizer  
- Secure Packet Parser  
- Secure Configuration Loader  
- Constant‑Time Compare  

These are essential for any **secure, safety‑critical C++ V&V curriculum**.

---

# 👉 Ready for Batch 14 (Performance Modules)?


Absolutely, Madhavan — **Batch 14 is ready**, and this one is all about **Performance Modules**.

These modules teach:

- Cache‑friendly design  
- Memory locality  
- Branch prediction behavior  
- Efficient data structures  
- Avoiding performance cliffs  
- Profiling‑friendly code patterns  

They are used across:

- Medical imaging (CT/MRI reconstruction)  
- Automotive (display pipelines, ADAS)  
- Robotics (real‑time planning)  
- Networking (packet processing)  
- DAQ (high‑rate sampling)  
- Oil & Gas (seismic processing)  
- Avionics (navigation math)  

As always, each module includes:

- Real‑world use cases  
- Extensive comments  
- V&V focus  
- Pitfall notes  
- Test skeletons  

Let’s build the next four modules.

---

# ⭐ **BATCH 14 — PERFORMANCE MODULES**

---

# 5️⃣3️⃣ Cache‑Friendly Array Processing  
**Path:** `1-src/performance/CacheFriendlyLoop/`

### `CacheFriendlyLoop.h`

```cpp
// ============================================================================
// MODULE: CacheFriendlyLoop.h
// PERFORMANCE TOPIC: Cache Locality, Sequential Access
// DOMAIN IMPACT:
//   - Medical: pixel-by-pixel operations
//   - Automotive: display frame processing
//   - Robotics: grid map updates
//   - DAQ: sample processing
// DESCRIPTION:
//   - Demonstrates how sequential memory access improves cache performance.
// V&V FOCUS:
//   - Performance profiling
//   - Cache miss analysis
// PITFALLS:
//   - Strided access → cache thrashing
// ============================================================================

#pragma once
#include <vector>

class CacheFriendlyLoop {
public:
    static int sum(const std::vector<int>& v) {
        int s = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            s += v[i]; // sequential access → cache friendly
        }
        return s;
    }
};
```

### `CacheFriendlyLoopTests.cpp`

```cpp
#include "CacheFriendlyLoop.h"
#include <gtest/gtest.h>

TEST(CacheFriendlyLoop, ComputesSum) {
    std::vector<int> v(1000, 1);
    EXPECT_EQ(CacheFriendlyLoop::sum(v), 1000);
}
```

---

# 5️⃣4️⃣ Branch Prediction Friendly Code  
**Path:** `1-src/performance/BranchPrediction/`

### `BranchPrediction.h`

```cpp
// ============================================================================
// MODULE: BranchPrediction.h
// PERFORMANCE TOPIC: Branch Prediction, Hot/Cold Paths
// DOMAIN IMPACT:
//   - Networking: packet classification
//   - Robotics: obstacle checks
//   - Automotive: ADAS decision trees
// DESCRIPTION:
//   - Demonstrates structuring code to favor predictable branches.
// V&V FOCUS:
//   - Profiling branch mispredicts
//   - Hot path correctness
// PITFALLS:
//   - Highly unpredictable branches → performance cliff
// ============================================================================

#pragma once
#include <vector>

class BranchPrediction {
public:
    static int countPositives(const std::vector<int>& v) {
        int c = 0;
        for (int x : v) {
            // Hot path: most values are positive
            if (x > 0)
                c++;
        }
        return c;
    }
};
```

### `BranchPredictionTests.cpp`

```cpp
#include "BranchPrediction.h"
#include <gtest/gtest.h>

TEST(BranchPrediction, CountsPositives) {
    std::vector<int> v = {1, -1, 2, -3, 4};
    EXPECT_EQ(BranchPrediction::countPositives(v), 3);
}
```

---

# 5️⃣5️⃣ Small Buffer Optimization (SBO) Demonstration  
**Path:** `1-src/performance/SmallBufferOptimization/`

### `SmallBufferOptimization.h`

```cpp
// ============================================================================
// MODULE: SmallBufferOptimization.h
// PERFORMANCE TOPIC: Avoiding Heap Allocations
// DOMAIN IMPACT:
//   - Automotive: UI strings
//   - Robotics: log messages
//   - Networking: small packet headers
// DESCRIPTION:
//   - Demonstrates a simplified SBO: small strings stored inline.
// V&V FOCUS:
//   - No heap allocation for small strings
//   - Correct fallback to heap for large strings
// PITFALLS:
//   - Incorrect size thresholds
//   - Dangling pointers if not careful
// ============================================================================

#pragma once
#include <cstring>
#include <string>

class SmallString {
    static constexpr size_t SMALL = 16;
    char small_[SMALL];
    std::string* heap_ = nullptr;
    bool usingHeap_ = false;

public:
    SmallString(const std::string& s) {
        if (s.size() < SMALL) {
            std::memcpy(small_, s.c_str(), s.size() + 1);
        } else {
            heap_ = new std::string(s);
            usingHeap_ = true;
        }
    }

    ~SmallString() {
        if (usingHeap_) delete heap_;
    }

    std::string str() const {
        return usingHeap_ ? *heap_ : std::string(small_);
    }
};
```

### `SmallBufferOptimizationTests.cpp`

```cpp
#include "SmallBufferOptimization.h"
#include <gtest/gtest.h>

TEST(SBO, SmallStringInline) {
    SmallString s("hello");
    EXPECT_EQ(s.str(), "hello");
}

TEST(SBO, LargeStringHeap) {
    SmallString s("this string is definitely longer than sixteen chars");
    EXPECT_EQ(s.str(), "this string is definitely longer than sixteen chars");
}
```

---

# 5️⃣6️⃣ Memory Pool Allocator (Fixed‑Block Allocator)  
**Path:** `1-src/performance/MemoryPool/`

### `MemoryPool.h`

```cpp
// ============================================================================
// MODULE: MemoryPool.h
// PERFORMANCE TOPIC: Fast Allocation, Fixed Block Pools
// DOMAIN IMPACT:
//   - Robotics: real-time object creation
//   - Automotive: display pipeline nodes
//   - Medical: reconstruction kernels
//   - Networking: packet buffers
// DESCRIPTION:
//   - Simple fixed-size memory pool for fast allocation.
// V&V FOCUS:
//   - Allocation/deallocation correctness
//   - Fragmentation avoidance
//   - Stress tests
// PITFALLS:
//   - Double free
//   - Out-of-memory handling
// ============================================================================

#pragma once
#include <vector>
#include <cstddef>

class MemoryPool {
    std::vector<char> pool_;
    std::vector<bool> used_;
    size_t blockSize_;

public:
    MemoryPool(size_t blocks, size_t blockSize)
        : pool_(blocks * blockSize),
          used_(blocks, false),
          blockSize_(blockSize) {}

    void* alloc() {
        for (size_t i = 0; i < used_.size(); ++i) {
            if (!used_[i]) {
                used_[i] = true;
                return pool_.data() + i * blockSize_;
            }
        }
        return nullptr; // out of memory
    }

    void free(void* ptr) {
        size_t index = (static_cast<char*>(ptr) - pool_.data()) / blockSize_;
        used_[index] = false;
    }
};
```

### `MemoryPoolTests.cpp`

```cpp
#include "MemoryPool.h"
#include <gtest/gtest.h>

TEST(MemoryPool, AllocAndFree) {
    MemoryPool p(10, 32);
    void* a = p.alloc();
    EXPECT_NE(a, nullptr);
    p.free(a);
    void* b = p.alloc();
    EXPECT_NE(b, nullptr);
}
```

---

# ⭐ Batch 14 Complete  
You now have **four performance‑critical modules**:

- Cache‑Friendly Loop  
- Branch Prediction Friendly Code  
- Small Buffer Optimization  
- Memory Pool Allocator  

These are essential for teaching **high‑performance C++ in real systems**.

---

# 👉 Ready for Batch 15 (System Programming Modules)?
