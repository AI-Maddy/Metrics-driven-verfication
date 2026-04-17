// ============================================================================
// MODULE: ComplementaryFilter.h
// DOMAIN: Robotics (Localization, State Estimation)
// USE CASE:
//   - Fuse IMU yaw rate with wheel-encoder heading.
// INDUSTRY EXAMPLES:
//   - Mobile robots
//   - Autonomous forklifts
//   - Delivery robots
// PURPOSE:
//   - Demonstrates:
//       * Complementary filtering
//       * Drift correction
//       * Deterministic fusion logic
// V&V FOCUS:
//   - Drift tests
//   - Spike rejection
//   - Boundary tests
// PITFALLS:
//   - Incorrect alpha tuning
//   - Angle wrap-around
// ============================================================================

#pragma once
#include <cmath>

class ComplementaryFilter {
    float heading_ = 0.0f;

public:
    float update(float imuYawRate, float encHeading, float dt) {
        float imuHeading = heading_ + imuYawRate * dt;

        // Complementary filter: 98% IMU, 2% encoder
        heading_ = 0.98f * imuHeading + 0.02f * encHeading;

        // Normalize angle
        while (heading_ > M_PI) heading_ -= 2*M_PI;
        while (heading_ < -M_PI) heading_ += 2*M_PI;

        return heading_;
    }
};
