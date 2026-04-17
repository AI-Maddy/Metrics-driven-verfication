// ============================================================================
// MODULE: TimingFaultInjector.h
// DOMAIN: Real-Time Systems (Automotive, Avionics, Robotics, DAQ)
// USE CASE:
//   - Inject timing faults into periodic tasks.
// FAULT TYPES:
//   - JITTER: random timing variation
//   - OVERRUN: simulate long execution
//   - FREEZE: stop time progression
// PURPOSE:
//   - Demonstrates:
//       * Timing perturbation
//       * Deterministic simulation
// V&V FOCUS:
//   - Deadline monitoring
//   - Watchdog behavior
//   - Real-time robustness
// ============================================================================

#pragma once
#include <random>

enum class TimingFaultType { NONE, JITTER, OVERRUN, FREEZE };

class TimingFaultInjector {
    TimingFaultType type_ = TimingFaultType::NONE;
    float param_ = 0.0f;
    std::mt19937 rng_{1234};
    std::normal_distribution<float> jitter_{0.0f, 1.0f};

public:
    void setFault(TimingFaultType t, float param = 0.0f) {
        type_ = t;
        param_ = param;
    }

    float apply(float dt) {
        switch (type_) {
            case TimingFaultType::NONE:
                return dt;

            case TimingFaultType::JITTER:
                return dt + jitter_(rng_) * param_;

            case TimingFaultType::OVERRUN:
                return dt + param_;

            case TimingFaultType::FREEZE:
                return 0.0f;
        }
        return dt;
    }
};
