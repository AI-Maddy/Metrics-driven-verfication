// ============================================================================
// MODULE: ISRQueue.h
// DOMAIN: Embedded OS (Interrupt Handling)
// USE CASE:
//   - Pass data from ISR to main loop safely.
// INDUSTRY EXAMPLES:
//   - Automotive crankshaft/camshaft sensors
//   - Robotics encoder interrupts
//   - Industrial high-speed counters
// PURPOSE:
//   - Demonstrates:
//       * ISR-safe enqueue (lock-free)
//       * Task-side dequeue
//       * Deterministic communication
// V&V FOCUS:
//   - Overflow tests
//   - ISR/task race conditions
// PITFALLS:
//   - Using non-atomic operations in ISR
//   - Blocking inside ISR
// ============================================================================

#pragma once
#include <atomic>
#include <cstddef>

template<typename T, size_t N>
class ISRQueue {
    T buf_[N];
    std::atomic<size_t> head_{0};
    std::atomic<size_t> tail_{0};

public:
    // ISR context: must be lock-free and non-blocking
    bool isrPush(const T& v) {
        size_t h = head_.load(std::memory_order_relaxed);
        size_t n = (h + 1) % N;
        if (n == tail_.load(std::memory_order_acquire))
            return false; // full
        buf_[h] = v;
        head_.store(n, std::memory_order_release);
        return true;
    }

    // Task context
    bool pop(T& out) {
        size_t t = tail_.load(std::memory_order_relaxed);
        if (t == head_.load(std::memory_order_acquire))
            return false; // empty
        out = buf_[t];
        tail_.store((t + 1) % N, std::memory_order_release);
        return true;
    }
};
