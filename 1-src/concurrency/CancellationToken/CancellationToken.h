// ============================================================================
// MODULE: CancellationToken.h
// DOMAIN: Concurrency (Robotics, DAQ, Networking)
// USE CASE:
//   - Cooperative cancellation of long-running tasks.
// PURPOSE:
//   - Demonstrates:
//       * Thread-safe cancellation flag
//       * Cooperative stop pattern
// V&V FOCUS:
//   - Cancellation timing
//   - Thread exit correctness
// PITFALLS:
//   - Forceful thread termination (unsafe)
//   - Non-atomic flags
// ============================================================================

#pragma once
#include <atomic>

class CancellationToken {
    std::atomic<bool> cancel_{false};

public:
    void requestCancel() { cancel_.store(true, std::memory_order_release); }
    bool isCancelled() const { return cancel_.load(std::memory_order_acquire); }
};
