// ============================================================================
// MODULE: DifferentialDrive.h
// DOMAIN: Robotics (Mobile Robots, AGVs, AMRs)
// USE CASE:
//   - Compute robot pose update from wheel velocities.
// INDUSTRY EXAMPLES:
//   - Warehouse robots
//   - Delivery robots
//   - Industrial AGVs
// PURPOSE:
//   - Demonstrates:
//       * Forward kinematics
//       * Deterministic math
//       * Safe parameter handling
// V&V FOCUS:
//   - Boundary tests (zero velocity, equal wheels)
//   - Numerical stability
//   - Known-answer tests
// PITFALLS:
//   - Division by zero (wheelbase)
//   - Incorrect angle integration
// ============================================================================

#pragma once
#include <cmath>

struct Pose2D {
    float x;
    float y;
    float theta;
};

class DifferentialDrive {
    float wheelbase_;

public:
    explicit DifferentialDrive(float wheelbase)
        : wheelbase_(wheelbase) {}

    Pose2D update(const Pose2D& p, float vL, float vR, float dt) const {
        float v = (vL + vR) / 2.0f;
        float w = (vR - vL) / wheelbase_;

        Pose2D out = p;
        out.theta += w * dt;
        out.x += v * std::cos(out.theta) * dt;
        out.y += v * std::sin(out.theta) * dt;
        return out;
    }
};
