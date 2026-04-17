// ============================================================================
// MODULE: RingBuffer.h
// DOMAIN: Hard Real-Time (DAQ, Robotics, Avionics, Medical Imaging)
// USE CASE:
//   - High-frequency data acquisition with zero dynamic allocation.
// INDUSTRY EXAMPLES:
//   - DAQ: 100 kHz ADC sampling
//   - Robotics: IMU data buffering
//   - Avionics: sensor fusion buffers
//   - Medical: ultrasound acquisition
// PURPOSE:
//   - Demonstrates:
//       * Lock-free design
//       * Preallocated memory
//       * Deterministic enqueue/dequeue
// V&V FOCUS:
//   - WCET for push/pop
//   - Jitter analysis
//   - Stress testing under load
// PITFALLS:
//   - Buffer overrun/underrun
//   - Incorrect memory ordering
// ============================================================================

#pragma once
#include <array>
#include <atomic>

template<size_t N>
class RingBuffer {
    std::array<int, N> buf_;
    std::atomic<size_t> head_{0};
    std::atomic<size_t> tail_{0};

public:
    bool pushISR(int v) noexcept {
        size_t h = head_.load(std::memory_order_relaxed);
        size_t next = (h + 1) % N;

        if (next == tail_.load(std::memory_order_acquire))
            return false; // full

        buf_[h] = v;
        head_.store(next, std::memory_order_release);
        return true;
    }

    bool pop(int& out) noexcept {
        size_t t = tail_.load(std::memory_order_relaxed);
        if (t == head_.load(std::memory_order_acquire))
            return false; // empty

        out = buf_[t];
        tail_.store((t + 1) % N, std::memory_order_release);
        return true;
    }
};
