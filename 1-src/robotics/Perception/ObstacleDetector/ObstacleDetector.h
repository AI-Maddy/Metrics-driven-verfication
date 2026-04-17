// ============================================================================
// MODULE: ObstacleDetector.h
// DOMAIN: Robotics (Perception)
// USE CASE:
//   - Detect obstacles from range sensor data.
// INDUSTRY EXAMPLES:
//   - LIDAR-based obstacle detection
//   - Ultrasonic sensors
//   - Depth cameras
// PURPOSE:
//   - Demonstrates:
//       * Threshold-based detection
//       * Safety margins
//       * Deterministic logic
// V&V FOCUS:
//   - Boundary tests
//   - False positive/negative analysis
//   - Fault injection (spikes, dropouts)
// PITFALLS:
//   - No hysteresis → flickering
//   - Incorrect threshold tuning
// ============================================================================

#pragma once
#include <vector>

class ObstacleDetector {
    float threshold_;

public:
    explicit ObstacleDetector(float threshold)
        : threshold_(threshold) {}

    bool detect(const std::vector<float>& ranges) const {
        for (float r : ranges) {
            if (r > 0 && r < threshold_)
                return true;
        }
        return false;
    }
};
