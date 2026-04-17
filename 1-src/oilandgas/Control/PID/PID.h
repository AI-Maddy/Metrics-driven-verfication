// ============================================================================
// MODULE: PID.h
// DOMAIN: Industrial Control (Oil & Gas, Chemical, Power)
// USE CASE:
//   - Control pressure, flow, temperature, level.
// INDUSTRY EXAMPLES:
//   - Refinery temperature loops
//   - Pipeline flow control
//   - Separator level control
// PURPOSE:
//   - Demonstrates:
//       * Deterministic PID loop
//       * Anti-windup
//       * Output clamping
// V&V FOCUS:
//   - Step response tests
//   - Saturation tests
//   - Anti-windup behavior
// PITFALLS:
//   - Integral windup
//   - Incorrect dt handling
// ============================================================================

#pragma once
#include <algorithm>

class PID {
    float kp_, ki_, kd_;
    float integral_ = 0.0f;
    float lastErr_ = 0.0f;
    bool first_ = true;
    float outMin_, outMax_;

public:
    PID(float kp, float ki, float kd, float outMin, float outMax)
        : kp_(kp), ki_(ki), kd_(kd), outMin_(outMin), outMax_(outMax) {}

    float update(float setpoint, float pv, float dt) {
        float err = setpoint - pv;

        if (first_) {
            first_ = false;
            lastErr_ = err;
        }

        integral_ += err * dt;
        float derivative = (err - lastErr_) / dt;
        lastErr_ = err;

        float out = kp_*err + ki_*integral_ + kd_*derivative;

        // Clamp output
        if (out > outMax_) {
            out = outMax_;
            integral_ -= err * dt; // anti-windup
        } else if (out < outMin_) {
            out = outMin_;
            integral_ -= err * dt;
        }

        return out;
    }
};
