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
