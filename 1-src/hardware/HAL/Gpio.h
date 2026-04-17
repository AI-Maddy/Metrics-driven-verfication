#pragma once
#include <cstdint>

class Gpio {
    volatile uint32_t* reg_;
public:
    explicit Gpio(uint32_t* base) : reg_(base) {}

    void setOutput() { *reg_ |= (1u << 0); }
    void setInput()  { *reg_ &= ~(1u << 0); }
};
