// ============================================================================
// MODULE: ProducerConsumerQueue.h
// DOMAIN: Multithreading (DAQ, Robotics, Networking, Automotive)
// USE CASE:
//   - Producers generate data; consumers process it.
// INDUSTRY EXAMPLES:
//   - DAQ: sensor → buffer → processing
//   - Robotics: sensor → control loop
//   - Networking: packet queue
//   - Automotive: display pipeline stages
// PURPOSE:
//   - Demonstrates:
//       * Condition variables
//       * Blocking queue
//       * Thread-safe producer/consumer model
// V&V FOCUS:
//   - Deadlock detection
//   - Blocking behavior correctness
//   - Stress testing
// PITFALLS:
//   - Missed wakeups
//   - Spurious wakeups
// ============================================================================

#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>

template<typename T>
class ProducerConsumerQueue {
    std::queue<T> q_;
    std::mutex m_;
    std::condition_variable cv_;

public:
    void push(T v) {
        {
            std::lock_guard<std::mutex> lock(m_);
            q_.push(std::move(v));
        }
        cv_.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(m_);
        cv_.wait(lock, [&] { return !q_.empty(); });
        T v = std::move(q_.front());
        q_.pop();
        return v;
    }
};
