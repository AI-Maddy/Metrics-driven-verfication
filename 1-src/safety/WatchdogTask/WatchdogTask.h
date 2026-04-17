// ============================================================================
// MODULE: WatchdogTask.h
// DOMAIN: Safety-Critical, Real-Time
// USE CASE:
//   - Detect stalled or hung tasks and trigger a safe reaction.
//   - Automotive: display pipeline watchdog.
//   - Avionics: flight control loop watchdog.
//   - Robotics: control loop heartbeat.
// PURPOSE:
//   - Demonstrates:
//       * Watchdog pattern
//       * Heartbeat mechanism
//       * Timeout detection
// V&V FOCUS:
//   - Timing tests (simulated)
//   - Fault-injection (missing heartbeat)
//   - Correct transition to "expired" state
// ============================================================================

#pragma once
#include <chrono>

class WatchdogTask {
public:
    using Clock = std::chrono::steady_clock;

private:
    Clock::time_point lastKick_;
    std::chrono::milliseconds timeout_;
    bool expired_ = false;

public:
    explicit WatchdogTask(std::chrono::milliseconds timeout)
        : lastKick_(Clock::now()), timeout_(timeout) {}

    void kick() {
        lastKick_ = Clock::now();
        expired_ = false;
    }

    void check() {
        auto now = Clock::now();
        if (now - lastKick_ > timeout_) {
            expired_ = true;
        }
    }

    bool isExpired() const noexcept {
        return expired_;
    }
};
