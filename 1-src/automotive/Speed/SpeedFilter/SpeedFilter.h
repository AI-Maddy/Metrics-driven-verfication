// ============================================================================
// MODULE: SpeedFilter.h
// DOMAIN: Automotive (Powertrain, ADAS, Body)
// USE CASE:
//   - Filter noisy wheel-speed sensor data.
//   - Reject implausible jumps (e.g., 0 → 200 km/h in 10 ms).
// INDUSTRY EXAMPLES:
//   - ABS/ESP wheel speed
//   - ADAS speed estimation
//   - Instrument cluster smoothing
// PURPOSE:
//   - Demonstrates:
//       * Low-pass filtering
//       * Plausibility checks
//       * Safety validation
// V&V FOCUS:
//   - Boundary tests
//   - Fault injection (spikes)
//   - Rate-of-change limits
// PITFALLS:
//   - Over-smoothing → lag
//   - Too strict → false rejections
// ============================================================================

#pragma once
#include <cmath>

class SpeedFilter {
    float last_ = 0.0f;
    bool first_ = true;

public:
    float update(float raw, float dt) {
        if (first_) {
            first_ = false;
            last_ = raw;
            return raw;
        }

        // Reject implausible jumps (> 30 m/s²)
        float dv = raw - last_;
        if (std::fabs(dv / dt) > 30.0f)
            return last_;

        // Low-pass filter (alpha = 0.2)
        float filtered = last_ + 0.2f * (raw - last_);
        last_ = filtered;
        return filtered;
    }
};
