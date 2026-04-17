#pragma once
#include <cstdint>

class CounterISR {
    volatile uint32_t count_ = 0;
public:
    void handleInterrupt() noexcept {
        count_++;
    }
    uint32_t value() const { return count_; }
};
