// ============================================================================
// MODULE: Watchdog.h
// DOMAIN: Safety-Critical Systems (Automotive, Avionics, Medical)
// USE CASE:
//   - Detect stalled tasks and trigger a safe-state action.
// INDUSTRY EXAMPLES:
//   - Automotive ECUs (ASIL-B/C/D)
//   - Avionics flight computers
//   - Medical infusion pumps
// PURPOSE:
//   - Demonstrates:
//       * Watchdog pattern
//       * Heartbeat mechanism
//       * Safe-state triggering
// V&V FOCUS:
//   - Timeout tests
//   - Heartbeat jitter tests
// PITFALLS:
//   - Using system clock instead of monotonic
//   - Missing safe-state action
// ============================================================================

#pragma once
#include <chrono>

class Watchdog {
    using Clock = std::chrono::steady_clock;

    Clock::time_point expiry_;
    std::chrono::milliseconds timeout_;

public:
    explicit Watchdog(std::chrono::milliseconds timeout)
        : timeout_(timeout),
          expiry_(Clock::now() + timeout) {}

    void kick() {
        expiry_ = Clock::now() + timeout_;
    }

    bool expired() const {
        return Clock::now() > expiry_;
    }
};
