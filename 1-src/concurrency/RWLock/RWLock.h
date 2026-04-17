// ============================================================================
// MODULE: RWLock.h
// DOMAIN: Concurrency (Databases, Robotics Maps, Shared State)
// USE CASE:
//   - Multiple readers, single writer with fairness.
// PURPOSE:
//   - Demonstrates:
//       * Reader-writer lock
//       * Fairness (writers don't starve)
// V&V FOCUS:
//   - Stress tests
//   - Writer fairness
// PITFALLS:
//   - Reader starvation
//   - Writer starvation
// ============================================================================

#pragma once
#include <mutex>
#include <condition_variable>

class RWLock {
    std::mutex m_;
    std::condition_variable cv_;
    int readers_ = 0;
    bool writer_ = false;
    int waitingWriters_ = 0;

public:
    void lockRead() {
        std::unique_lock<std::mutex> lk(m_);
        cv_.wait(lk, [&] { return !writer_ && waitingWriters_ == 0; });
        readers_++;
    }

    void unlockRead() {
        std::lock_guard<std::mutex> lk(m_);
        readers_--;
        if (readers_ == 0)
            cv_.notify_all();
    }

    void lockWrite() {
        std::unique_lock<std::mutex> lk(m_);
        waitingWriters_++;
        cv_.wait(lk, [&] { return !writer_ && readers_ == 0; });
        waitingWriters_--;
        writer_ = true;
    }

    void unlockWrite() {
        std::lock_guard<std::mutex> lk(m_);
        writer_ = false;
        cv_.notify_all();
    }
};
