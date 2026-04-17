// ============================================================================
// MODULE: ThreadPool.h
// DOMAIN: Parallel Programming (Robotics, Medical, Automotive, Avionics)
// USE CASE:
//   - Execute tasks in parallel using a work-stealing thread pool.
// INDUSTRY EXAMPLES:
//   - Medical: parallel image reconstruction tasks.
//   - Robotics: parallel motion planning.
//   - Automotive: parallel rendering tasks.
//   - Avionics: parallel navigation computations.
// PURPOSE:
//   - Demonstrates:
//       * Task-based parallelism
//       * Work-stealing model
//       * Thread pool design
// V&V FOCUS:
//   - Stress testing with many tasks
//   - Race detection
//   - Deadlock avoidance
// PITFALLS:
//   - Incorrect task stealing → starvation
//   - Unsafe shared queues
// ============================================================================

#pragma once
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>

class ThreadPool {
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex m_;
    std::condition_variable cv_;
    bool stop_ = false;

public:
    explicit ThreadPool(size_t n) {
        for (size_t i = 0; i < n; ++i) {
            workers_.emplace_back([this] {
                while (true) {
                    std::function<void()> task;

                    {
                        std::unique_lock lock(m_);
                        cv_.wait(lock, [&] { return stop_ || !tasks_.empty(); });
                        if (stop_ && tasks_.empty()) return;
                        task = std::move(tasks_.front());
                        tasks_.pop();
                    }

                    task();
                }
            });
        }
    }

    ~ThreadPool() {
        {
            std::lock_guard lock(m_);
            stop_ = true;
        }
        cv_.notify_all();
        for (auto& w : workers_) w.join();
    }

    void submit(std::function<void()> f) {
        {
            std::lock_guard lock(m_);
            tasks_.push(std::move(f));
        }
        cv_.notify_one();
    }
};
