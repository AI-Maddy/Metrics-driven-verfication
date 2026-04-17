// ============================================================================
// MODULE: ThreadSafeCounter.h
// DOMAIN: Multithreading (Networking, DAQ, Robotics, Automotive)
// USE CASE:
//   - Maintain a shared counter safely across multiple threads.
// INDUSTRY EXAMPLES:
//   - Networking: packet counters
//   - DAQ: sample counters
//   - Robotics: encoder tick counters
//   - Automotive: display frame counters
// PURPOSE:
//   - Demonstrates:
//       * Mutex-based synchronization
//       * Race-free increments
//       * Thread-safe read/write
// V&V FOCUS:
//   - Race detection (TSAN)
//   - Stress testing with many threads
//   - Correctness under contention
// PITFALLS:
//   - Missing lock → race conditions
//   - Holding lock too long → contention
// ============================================================================

#pragma once
#include <mutex>

class ThreadSafeCounter {
    mutable std::mutex m_;
    int value_ = 0;

public:
    void increment() {
        std::lock_guard<std::mutex> lock(m_);
        value_++;
    }

    int get() const {
        std::lock_guard<std::mutex> lock(m_);
        return value_;
    }
};
