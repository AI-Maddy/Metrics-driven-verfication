// ============================================================================
// MODULE: MotionQueue.h
// DOMAIN: Robotics (Motion Control)
// USE CASE:
//   - Queue velocity commands with rate limiting.
// INDUSTRY EXAMPLES:
//   - Differential drive robots
//   - Industrial AMRs
//   - Service robots
// PURPOSE:
//   - Demonstrates:
//       * Command queue
//       * Rate limiting
//       * Safety constraints
// V&V FOCUS:
//   - Boundary tests
//   - Rate limit enforcement
//   - Queue overflow handling
// PITFALLS:
//   - Unbounded queue growth
//   - Ignoring rate limits
// ============================================================================

#pragma once
#include <queue>
#include <algorithm>

struct MotionCmd {
    float v;   // linear velocity
    float w;   // angular velocity
};

class MotionQueue {
    std::queue<MotionCmd> q_;
    float maxV_;
    float maxW_;

public:
    MotionQueue(float maxV, float maxW)
        : maxV_(maxV), maxW_(maxW) {}

    void push(MotionCmd c) {
        c.v = std::clamp(c.v, -maxV_, maxV_);
        c.w = std::clamp(c.w, -maxW_, maxW_);
        q_.push(c);
    }

    bool pop(MotionCmd& out) {
        if (q_.empty()) return false;
        out = q_.front();
        q_.pop();
        return true;
    }
};
