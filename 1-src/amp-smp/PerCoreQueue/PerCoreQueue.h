// ============================================================================
// MODULE: PerCoreQueue.h
// DOMAIN: AMP (Asymmetric Multi-Processing)
// USE CASE:
//   - Each CPU core has its own queue to avoid shared-state contention.
// INDUSTRY EXAMPLES:
//   - Robotics: per-core motion planning tasks
//   - Avionics: partitioned scheduling
//   - Networking: per-core NIC queues
//   - DAQ: per-core processing pipelines
// PURPOSE:
//   - Demonstrates:
//       * AMP design (no shared state)
//       * Per-core isolation
//       * Deterministic task assignment
// V&V FOCUS:
//   - No shared memory races
//   - Correct per-core routing
//   - Stress testing with many tasks
// PITFALLS:
//   - Incorrect core ID mapping
//   - Silent task loss
// ============================================================================

#pragma once
#include <vector>
#include <queue>
#include <mutex>

class PerCoreQueue {
    std::vector<std::queue<int>> queues_;
    std::vector<std::mutex> locks_;

public:
    explicit PerCoreQueue(size_t cores)
        : queues_(cores), locks_(cores) {}

    void push(int coreId, int value) {
        std::lock_guard<std::mutex> lock(locks_[coreId]);
        queues_[coreId].push(value);
    }

    bool pop(int coreId, int& out) {
        std::lock_guard<std::mutex> lock(locks_[coreId]);
        if (queues_[coreId].empty()) return false;
        out = queues_[coreId].front();
        queues_[coreId].pop();
        return true;
    }
};
