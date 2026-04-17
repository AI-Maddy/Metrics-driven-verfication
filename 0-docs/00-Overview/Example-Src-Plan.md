# ⭐ **PREVIEW: Example C++ Modules With Extensive Comments**  
*(One example per domain — the agent will generate ALL of them.)*

---

# 🚗 Automotive Display — Safe Frame Freeze Module

```cpp
// ============================================================================
// MODULE: SafeFrameFreeze.h
// DOMAIN: Automotive Display Systems
// USE CASE: Freeze last safe frame on sensor failure
// PURPOSE:
//   - When a critical sensor (speed, RPM, ADAS camera) fails, the display must
//     freeze the last known safe frame and enter a safe rendering mode.
//   - This module demonstrates:
//       * Safety-critical state machine
//       * Fault detection
//       * Safe-state override
//       * Deterministic behavior
//       * MC/DC testability
// ============================================================================

#pragma once
#include <string>
#include <optional>

enum class DisplayState {
    Normal,
    Frozen,
    Fault
};

class SafeFrameFreeze {
    DisplayState state_ = DisplayState::Normal;
    std::optional<std::string> lastFrame_;

public:
    // Called every frame during normal operation
    void updateFrame(const std::string& frame) {
        if (state_ == DisplayState::Normal)
            lastFrame_ = frame;
    }

    // Called when a sensor fault is detected
    void onSensorFault() {
        state_ = DisplayState::Frozen;
    }

    // Returns the frame to render
    std::string render() const {
        if (state_ == DisplayState::Frozen && lastFrame_)
            return *lastFrame_; // Freeze last safe frame

        return lastFrame_.value_or("BLACK_FRAME");
    }

    DisplayState state() const { return state_; }
};
```

---

# 🩺 Medical Image Processing — Reconstruction Fallback Module

```cpp
// ============================================================================
// MODULE: ReconstructionFallback.h
// DOMAIN: Medical Imaging (CT/MRI)
// USE CASE: GPU failure → fallback to CPU reconstruction
// PURPOSE:
//   - Medical imaging systems must ALWAYS produce an image, even if the GPU
//     pipeline fails.
//   - This module demonstrates:
//       * Fault tolerance
//       * Strategy pattern
//       * Redundant computation
//       * Deterministic fallback behavior
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>

class ReconstructionStrategy {
public:
    virtual ~ReconstructionStrategy() = default;
    virtual std::vector<float> reconstruct(const std::vector<float>& raw) = 0;
};

class GPUReconstruction : public ReconstructionStrategy {
public:
    std::vector<float> reconstruct(const std::vector<float>& raw) override {
        throw std::runtime_error("GPU failure"); // Simulated fault
    }
};

class CPUReconstruction : public ReconstructionStrategy {
public:
    std::vector<float> reconstruct(const std::vector<float>& raw) override {
        return raw; // Placeholder CPU reconstruction
    }
};

class ReconstructionFallback {
    ReconstructionStrategy* primary_;
    ReconstructionStrategy* backup_;

public:
    ReconstructionFallback(ReconstructionStrategy* p, ReconstructionStrategy* b)
        : primary_(p), backup_(b) {}

    std::vector<float> run(const std::vector<float>& raw) {
        try {
            return primary_->reconstruct(raw);
        } catch (...) {
            return backup_->reconstruct(raw);
        }
    }
};
```

---

# 🌐 Networking — Bounds‑Checked Packet Parser

```cpp
// ============================================================================
// MODULE: PacketParser.h
// DOMAIN: Networking
// USE CASE: Safe parsing of incoming packets
// PURPOSE:
//   - Prevent buffer overflows, malformed packet crashes, and security issues.
//   - Demonstrates:
//       * Input sanitization
//       * Bounds checking
//       * Fuzzing-friendly design
//       * Security metrics validation
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>

struct Packet {
    uint8_t version;
    uint16_t length;
    std::vector<uint8_t> payload;
};

class PacketParser {
public:
    Packet parse(const std::vector<uint8_t>& data) {
        if (data.size() < 3)
            throw std::runtime_error("Packet too small");

        Packet p;
        p.version = data[0];
        p.length = (data[1] << 8) | data[2];

        if (p.length != data.size() - 3)
            throw std::runtime_error("Length mismatch");

        p.payload.assign(data.begin() + 3, data.end());
        return p;
    }
};
```

---

# 📡 DAQ — High‑Frequency ISR‑Safe Ring Buffer

```cpp
// ============================================================================
// MODULE: RingBuffer.h
// DOMAIN: Data Acquisition (DAQ)
// USE CASE: High-frequency ADC sampling (100 kHz)
// PURPOSE:
//   - Demonstrates:
//       * Hard real-time constraints
//       * Zero dynamic allocation
//       * Lock-free design
//       * Deterministic timing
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
            return false; // Buffer full

        buf_[h] = v;
        head_.store(next, std::memory_order_release);
        return true;
    }

    bool pop(int& out) {
        size_t t = tail_.load(std::memory_order_relaxed);
        if (t == head_.load(std::memory_order_acquire))
            return false; // Empty

        out = buf_[t];
        tail_.store((t + 1) % N, std::memory_order_release);
        return true;
    }
};
```

---

# 🛢️ Oil & Gas — Pressure Safe‑State Controller

```cpp
// ============================================================================
// MODULE: PressureController.h
// DOMAIN: Oil & Gas
// USE CASE: Pressure > threshold → emergency shutdown
// PURPOSE:
//   - Demonstrates:
//       * Safety-critical logic
//       * MC/DC testability
//       * Fault injection
//       * Deterministic safe-state transitions
// ============================================================================

#pragma once

enum class PressureState { Normal, Warning, Emergency };

class PressureController {
    PressureState state_ = PressureState::Normal;
    float threshold_;

public:
    explicit PressureController(float t) : threshold_(t) {}

    void update(float pressure) {
        if (pressure > threshold_ * 1.2f)
            state_ = PressureState::Emergency;
        else if (pressure > threshold_)
            state_ = PressureState::Warning;
        else
            state_ = PressureState::Normal;
    }

    PressureState state() const { return state_; }
};
```

---

# ✈️ Avionics — Triple Modular Redundancy (TMR) Voter

```cpp
// ============================================================================
// MODULE: TMRVoter.h
// DOMAIN: Avionics
// USE CASE: Triple flight computer voting
// PURPOSE:
//   - Demonstrates:
//       * Redundancy
//       * Fault tolerance
//       * Divergence detection
//       * Safety-critical correctness
// ============================================================================

#pragma once
#include <stdexcept>

class TMRVoter {
public:
    int vote(int a, int b, int c) {
        if (a == b || a == c) return a;
        if (b == c) return b;
        throw std::runtime_error("TMR divergence");
    }
};
```

---

# 🤖 Robotics — Behavior State Machine

```cpp
// ============================================================================
// MODULE: RobotBehavior.h
// DOMAIN: Robotics
// USE CASE: Idle → Explore → Track → Dock
// PURPOSE:
//   - Demonstrates:
//       * State pattern
//       * Deterministic transitions
//       * Behavior modeling
//       * Transition matrix testability
// ============================================================================

#pragma once
#include <string>

enum class BehaviorState { Idle, Explore, Track, Dock };

class RobotBehavior {
    BehaviorState state_ = BehaviorState::Idle;

public:
    void explore() {
        if (state_ == BehaviorState::Idle)
            state_ = BehaviorState::Explore;
    }

    void track() {
        if (state_ == BehaviorState::Explore)
            state_ = BehaviorState::Track;
    }

    void dock() {
        if (state_ == BehaviorState::Track)
            state_ = BehaviorState::Dock;
    }

    BehaviorState state() const { return state_; }
};
```

---

# ⭐ READY FOR THE FULL SET?

The preview above shows the style and depth.  
The **full task** will generate:

- All **76 modules**  
- All **7 domain variants**  
- All **extensive comments**  
- All **header + source files**  
- All **test stubs**  
- All **pitfall variants**  
- All **pattern/idiom variants**  

This is a *large, multi‑file generation task* — perfect for the task agent.

---

## 🚀 I can generate the entire module set automatically.

Would you like me to:

### **A) Generate ALL modules (76+) in one batch**  
or  
### **B) Generate domain‑by‑domain (Automotive → Medical → Networking → …)**  
or  
### **C) Generate use‑case by use‑case**  
