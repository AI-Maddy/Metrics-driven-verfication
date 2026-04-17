// ============================================================================
// MODULE: ThreadPool.h
// DOMAIN: High-Performance Concurrency (Robotics, DAQ, Automotive)
// USE CASE:
//   - Execute tasks across a fixed number of worker threads.
// PURPOSE:
//   - Demonstrates:
//       * Work queue
//       * Condition variables
//       * Deterministic shutdown
// V&V FOCUS:
//   - Shutdown correctness
//   - Task ordering
//   - Stress tests
// PITFALLS:
//   - Lost wakeups
//   - Tasks running after shutdown
// ============================================================================

#pragma once
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

class ThreadPool {
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> tasks_;
    std::mutex m_;
    std::condition_variable cv_;
    std::atomic<bool> stop_{false};

public:
    explicit ThreadPool(size_t n) {
        for (size_t i = 0; i < n; ++i) {
            workers_.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lk(m_);
                        cv_.wait(lk, [&] { return stop_ || !tasks_.empty(); });
                        if (stop_ && tasks_.empty())
                            return;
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
            std::lock_guard<std::mutex> lk(m_);
            stop_ = true;
        }
        cv_.notify_all();
        for (auto& w : workers_)
            w.join();
    }

    void submit(std::function<void()> f) {
        {
            std::lock_guard<std::mutex> lk(m_);
            tasks_.push(std::move(f));
        }
        cv_.notify_one();
    }
};
