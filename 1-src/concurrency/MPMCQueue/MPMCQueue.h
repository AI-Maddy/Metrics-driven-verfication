// ============================================================================
// MODULE: MPMCQueue.h
// DOMAIN: High-Performance Concurrency (Networking, DAQ, Robotics)
// USE CASE:
//   - Multi-producer, multi-consumer lock-free queue.
// PURPOSE:
//   - Demonstrates:
//       * Atomic ring buffer
//       * ABA-safe indexing
//       * Deterministic memory ordering
// V&V FOCUS:
//   - Stress tests
//   - Ordering correctness
// PITFALLS:
//   - ABA problem
//   - Incorrect memory fences
// ============================================================================

#pragma once
#include <atomic>
#include <vector>

template<typename T>
class MPMCQueue {
    struct Cell {
        std::atomic<size_t> seq;
        T data;
    };

    std::vector<Cell> buffer_;
    size_t mask_;
    std::atomic<size_t> head_{0};
    std::atomic<size_t> tail_{0};

public:
    explicit MPMCQueue(size_t size)
        : buffer_(size), mask_(size - 1) {
        for (size_t i = 0; i < size; ++i)
            buffer_[i].seq.store(i, std::memory_order_relaxed);
    }

    bool enqueue(const T& v) {
        size_t h = head_.load(std::memory_order_relaxed);
        while (true) {
            Cell& c = buffer_[h & mask_];
            size_t seq = c.seq.load(std::memory_order_acquire);
            intptr_t diff = (intptr_t)seq - (intptr_t)h;
            if (diff == 0) {
                if (head_.compare_exchange_weak(h, h + 1))
                {
                    c.data = v;
                    c.seq.store(h + 1, std::memory_order_release);
                    return true;
                }
            } else if (diff < 0) {
                return false; // full
            } else {
                h = head_.load(std::memory_order_relaxed);
            }
        }
    }

    bool dequeue(T& out) {
        size_t t = tail_.load(std::memory_order_relaxed);
        while (true) {
            Cell& c = buffer_[t & mask_];
            size_t seq = c.seq.load(std::memory_order_acquire);
            intptr_t diff = (intptr_t)seq - (intptr_t)(t + 1);
            if (diff == 0) {
                if (tail_.compare_exchange_weak(t, t + 1))
                {
                    out = c.data;
                    c.seq.store(t + buffer_.size(), std::memory_order_release);
                    return true;
                }
            } else if (diff < 0) {
                return false; // empty
            } else {
                t = tail_.load(std::memory_order_relaxed);
            }
        }
    }
};
