// ============================================================================
// MODULE: SensorFaultInjector.h
// DOMAIN: Automotive, Robotics, Medical, Industrial
// USE CASE:
//   - Inject controlled faults into sensor readings.
// FAULT TYPES:
//   - STUCK_AT: constant value
//   - NOISE: random noise
//   - DROPOUT: zero or NaN
//   - DRIFT: slow deviation over time
// PURPOSE:
//   - Demonstrates:
//       * Deterministic fault injection
//       * Configurable fault profiles
// V&V FOCUS:
//   - Safety logic validation
//   - Plausibility checks
//   - Fault masking
// ============================================================================

#pragma once
#include <cmath>
#include <random>

enum class SensorFaultType { NONE, STUCK_AT, NOISE, DROPOUT, DRIFT };

class SensorFaultInjector {
    SensorFaultType type_ = SensorFaultType::NONE;
    float param_ = 0.0f;
    float drift_ = 0.0f;
    std::mt19937 rng_{12345};
    std::normal_distribution<float> noise_{0.0f, 1.0f};

public:
    void setFault(SensorFaultType t, float param = 0.0f) {
        type_ = t;
        param_ = param;
    }

    float apply(float v, float dt) {
        switch (type_) {
            case SensorFaultType::NONE:
                return v;

            case SensorFaultType::STUCK_AT:
                return param_;

            case SensorFaultType::NOISE:
                return v + noise_(rng_) * param_;

            case SensorFaultType::DROPOUT:
                return param_ == 0 ? 0.0f : NAN;

            case SensorFaultType::DRIFT:
                drift_ += param_ * dt;
                return v + drift_;
        }
        return v;
    }
};
