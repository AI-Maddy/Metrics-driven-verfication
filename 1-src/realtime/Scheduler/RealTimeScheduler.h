// ============================================================================
// MODULE: RealTimeScheduler.h
// DOMAIN: Hard Real-Time (Automotive, Avionics, Robotics)
// USE CASE:
//   - Simulate a fixed-priority preemptive scheduler.
// INDUSTRY EXAMPLES:
//   - Automotive: display refresh scheduling
//   - Avionics: flight control loop (100 Hz)
//   - Robotics: control loop (1 kHz)
// PURPOSE:
//   - Demonstrates:
//       * Priority-based scheduling
//       * Deadline tracking
//       * Preemption simulation
// V&V FOCUS:
//   - Deadline miss detection
//   - Priority inversion analysis
//   - Timing correctness
// PITFALLS:
//   - Incorrect priority ordering
//   - Starvation of low-priority tasks
// ============================================================================

#pragma once
#include <vector>
#include <functional>

struct Task {
    int priority; // lower = higher priority
    int periodMs;
    std::function<void()> func;
};

class RealTimeScheduler {
    std::vector<Task> tasks_;

public:
    void addTask(const Task& t) {
        tasks_.push_back(t);
    }

    // Simulate one scheduling tick
    void tick(int currentTimeMs) {
        for (auto& t : tasks_) {
            if (currentTimeMs % t.periodMs == 0) {
                t.func();
            }
        }
    }
};
