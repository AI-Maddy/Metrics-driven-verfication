// ============================================================================
// MODULE: CooperativeScheduler.h
// DOMAIN: Embedded OS (Automotive, Avionics, Robotics)
// USE CASE:
//   - Cooperative (non-preemptive) task scheduling.
// INDUSTRY EXAMPLES:
//   - AUTOSAR Runnable scheduling
//   - Bare-metal robotics controllers
//   - Medical device firmware loops
// PURPOSE:
//   - Demonstrates:
//       * Deterministic task order
//       * Cooperative yielding
//       * Static task registration
// V&V FOCUS:
//   - Task order correctness
//   - Yield behavior
//   - Starvation tests
// PITFALLS:
//   - Forgetting to yield → starvation
//   - Dynamic allocation in scheduler
// ============================================================================

#pragma once
#include <vector>
#include <functional>

class CooperativeScheduler {
    std::vector<std::function<void()>> tasks_;

public:
    void addTask(std::function<void()> t) {
        tasks_.push_back(std::move(t));
    }

    void runOnce() {
        for (auto& t : tasks_)
            t(); // cooperative: tasks must yield internally
    }
};
