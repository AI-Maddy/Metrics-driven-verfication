#pragma once
#include <mutex>

class ThreadSafeCounter {
    std::mutex m_;
    int value_ = 0;
public:
    void inc() {
        std::lock_guard<std::mutex> lock(m_);
        ++value_;
    }
    int get() const {
        return value_;
    }
};
