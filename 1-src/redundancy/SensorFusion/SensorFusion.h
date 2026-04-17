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
