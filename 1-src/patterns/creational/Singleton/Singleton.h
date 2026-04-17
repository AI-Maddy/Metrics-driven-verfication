#pragma once
#include <mutex>

// Singleton pattern — thread-safe Meyers singleton.
// Teaches: single-instance guarantee, thread safety, testability pitfalls.

class Singleton {
public:
    static Singleton& instance() {
        static Singleton inst;
        return inst;
    }

    void setValue(int v) {
        std::lock_guard<std::mutex> lock(m_);
        value_ = v;
    }

    int getValue() const {
        std::lock_guard<std::mutex> lock(m_);
        return value_;
    }

    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

private:
    Singleton() = default;
    mutable std::mutex m_;
    int value_ = 0;
};
