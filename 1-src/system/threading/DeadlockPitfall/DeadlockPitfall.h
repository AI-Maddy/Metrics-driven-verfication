// ============================================================================
// MODULE: DeadlockPitfall.h
// DOMAIN: Multithreading (Teaching Pitfalls)
// USE CASE:
//   - Demonstrate how deadlocks occur due to incorrect lock ordering.
// INDUSTRY EXAMPLES:
//   - Robotics: multi-joint control
//   - Networking: routing table + session table
//   - Automotive: display + telemetry locks
// PURPOSE:
//   - Demonstrates:
//       * Deadlock scenario
//       * Incorrect lock ordering
//       * Why static analysis + TSAN matter
// V&V FOCUS:
//   - Deadlock detection
//   - Static analysis warnings
//   - Thread sanitizer
// ============================================================================

#pragma once
#include <mutex>

class DeadlockPitfall {
    std::mutex m1_;
    std::mutex m2_;

public:
    // Thread A calls this
    void funcA() {
        std::lock_guard<std::mutex> lock1(m1_);
        std::lock_guard<std::mutex> lock2(m2_);
    }

    // Thread B calls this
    void funcB() {
        std::lock_guard<std::mutex> lock2(m2_);
        std::lock_guard<std::mutex> lock1(m1_);
    }
};
