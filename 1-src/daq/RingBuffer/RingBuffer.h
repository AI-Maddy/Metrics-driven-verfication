// ============================================================================
// MODULE: RingBuffer.h
// DOMAIN: DAQ, Real-Time Systems
// USE CASE:
//   - High-speed sample buffering without locks.
// INDUSTRY EXAMPLES:
//   - Vibration sensors (20–100 kHz)
//   - Automotive HIL rigs
//   - Aerospace telemetry
//   - Industrial accelerometers
// PURPOSE:
//   - Demonstrates:
//       * SPSC lock-free ring buffer
//       * Deterministic push/pop
//       * No dynamic allocation
// V&V FOCUS:
//   - Overflow tests
//   - Deterministic ordering
//   - Stress tests
// PITFALLS:
//   - Incorrect wrap-around
//   - Producer/consumer mismatch
// ============================================================================

#pragma once
#include <array>
#include <atomic>

template<typename T, size_t N>
class RingBuffer {
    std::array<T, N> buf_;
    std::atomic<size_t> head_{0};
    std::atomic<size_t> tail_{0};

public:
    bool push(const T& v) {
        size_t h = head_.load(std::memory_order_relaxed);
        size_t n = (h + 1) % N;
        if (n == tail_.load(std::memory_order_acquire))
            return false; // full
        buf_[h] = v;
        head_.store(n, std::memory_order_release);
        return true;
    }

    bool pop(T& out) {
        size_t t = tail_.load(std::memory_order_relaxed);
        if (t == head_.load(std::memory_order_acquire))
            return false; // empty
        out = buf_[t];
        tail_.store((t + 1) % N, std::memory_order_release);
        return true;
    }
};
