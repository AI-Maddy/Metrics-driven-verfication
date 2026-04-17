// ============================================================================
// MODULE: PriorityInversionDetector.h
// DOMAIN: Real-Time OS, Safety-Critical Systems
// USE CASE:
//   - Detect when a high-priority task is blocked too long on a mutex.
// INDUSTRY EXAMPLES:
//   - Avionics RTOS (ARINC-653 partitions)
//   - Automotive AUTOSAR OS
//   - Robotics real-time controllers
// PURPOSE:
//   - Demonstrates:
//       * Timing-based inversion detection
//       * Safety monitoring
// V&V FOCUS:
//   - Fault injection (delayed unlock)
//   - Boundary tests
// PITFALLS:
//   - False positives under jitter
//   - Using non-monotonic clocks
// ============================================================================

#pragma once
#include <chrono>

class PriorityInversionDetector {
    using Clock = std::chrono::steady_clock;

    std::chrono::milliseconds threshold_;
    Clock::time_point lockTime_;
    bool locked_ = false;

public:
    explicit PriorityInversionDetector(std::chrono::milliseconds threshold)
        : threshold_(threshold) {}

    void onLock() {
        locked_ = true;
        lockTime_ = Clock::now();
    }

    bool onUnlock() {
        if (!locked_) return false;
        locked_ = false;
        auto held = Clock::now() - lockTime_;
        return held > threshold_; // true = inversion detected
    }
};
