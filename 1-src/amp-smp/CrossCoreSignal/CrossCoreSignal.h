// ============================================================================
// MODULE: CrossCoreSignal.h
// DOMAIN: SMP (Cross-Core Communication)
// USE CASE:
//   - One CPU core signals another using atomic flags.
// INDUSTRY EXAMPLES:
//   - Automotive: GPU/CPU sync
//   - Networking: multi-core NIC coordination
//   - Robotics: sensor fusion pipeline sync
//   - Avionics: multi-core flight control coordination
// PURPOSE:
//   - Demonstrates:
//       * Atomic flags
//       * Release/acquire synchronization
//       * Cross-core event signaling
// V&V FOCUS:
//   - Memory ordering correctness
//   - Stress tests with many signals
//   - TSAN verification
// PITFALLS:
//   - Missing acquire → stale signal
//   - Busy-wait loops → CPU burn
// ============================================================================

#pragma once
#include <atomic>

class CrossCoreSignal {
    std::atomic<bool> flag_{false};

public:
    void signal() {
        flag_.store(true, std::memory_order_release);
    }

    bool checkAndClear() {
        bool wasSet = flag_.load(std::memory_order_acquire);
        if (wasSet) {
            flag_.store(false, std::memory_order_release);
        }
        return wasSet;
    }
};
