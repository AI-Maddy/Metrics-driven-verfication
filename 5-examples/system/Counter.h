#pragma once
#include <mutex>
// V&V Example: multi-threaded counter
// Teaches: race detection, deadlock detection, stress test stability

class Counter {
    std::mutex m_;
    int value_ = 0;
public:
    void inc() {
        std::lock_guard<std::mutex> lock(m_);
        ++value_;
    }
    int get() const { return value_; }
};
