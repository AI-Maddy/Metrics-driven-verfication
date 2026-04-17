#pragma once
#include <cstdint>
// V&V Example: ISR-safe counter
// Teaches: WCET, jitter, deadline miss rate, no-blocking constraint

class ISR_Counter {
    volatile uint32_t count_ = 0;
public:
    void isr() noexcept { count_++; }
    uint32_t value() const { return count_; }
};
