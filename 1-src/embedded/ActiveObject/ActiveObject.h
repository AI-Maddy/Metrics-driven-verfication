// ============================================================================
// MODULE: ActiveObject.h
// DOMAIN: Embedded Concurrency (Automotive, Medical, Robotics)
// USE CASE:
//   - Decouple event producers from consumers using an internal thread.
// INDUSTRY EXAMPLES:
//   - Automotive: display event loop
//   - Medical: image acquisition thread
//   - Robotics: motion command queue
// PURPOSE:
//   - Demonstrates:
//       * Active Object pattern
//       * Internal event queue
//       * Thread-based message handling
// V&V FOCUS:
//   - Concurrency correctness
//   - Queue ordering
//   - Stress tests with many events
// PITFALLS:
//   - Queue overflow
//   - Missed wakeups
// ============================================================================

#pragma once
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

class ActiveObject {
    std::queue<std::function<void()>> q_;
    std::mutex m_;
    std::condition_variable cv_;
    std::atomic<bool> running_{true};
    std::thread worker_;

public:
    ActiveObject() {
        worker_ = std::thread([this] {
            while (running_) {
                std::function<void()> task;

                {
                    std::unique_lock lock(m_);
                    cv_.wait(lock, [&] { return !q_.empty() || !running_; });
                    if (!running_) break;
                    task = std::move(q_.front());
                    q_.pop();
                }

                task();
            }
        });
    }

    ~ActiveObject() {
        running_ = false;
        cv_.notify_all();
        worker_.join();
    }

    void post(std::function<void()> f) {
        {
            std::lock_guard lock(m_);
            q_.push(std::move(f));
        }
        cv_.notify_one();
    }
};
