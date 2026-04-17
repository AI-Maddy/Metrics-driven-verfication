// ============================================================================
// MODULE: DeadlineMonitor.h
// DOMAIN: Real-Time Systems (Automotive, Avionics, Robotics)
// USE CASE:
//   - Detect if a periodic task misses its deadline.
// INDUSTRY EXAMPLES:
//   - Avionics flight control loops (e.g., 10 ms)
//   - Automotive ADAS perception loops
//   - Robotics control loops
// PURPOSE:
//   - Demonstrates:
//       * Deadline tracking
//       * Deterministic time measurement
//       * Safety fault signaling
// V&V FOCUS:
//   - Boundary tests (exact deadline)
//   - Fault injection (delayed execution)
// PITFALLS:
//   - Using non-monotonic clocks
//   - Incorrect period calculation
// ============================================================================

#pragma once
#include <chrono>

class DeadlineMonitor {
    using Clock = std::chrono::steady_clock;

    Clock::time_point nextDeadline_;
    std::chrono::milliseconds period_;

public:
    explicit DeadlineMonitor(std::chrono::milliseconds period)
        : period_(period),
          nextDeadline_(Clock::now() + period) {}

    bool check() {
        auto now = Clock::now();
        if (now > nextDeadline_) {
            nextDeadline_ = now + period_;
            return false; // missed deadline
        }
        nextDeadline_ += period_;
        return true;
    }
};
