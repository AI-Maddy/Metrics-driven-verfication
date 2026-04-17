#pragma once
#include <stdexcept>
// V&V Example: fault-tolerant fallback strategy
// Teaches: error-path coverage, exception safety, fallback correctness

class Primary {
public:
    int compute(int x) {
        if (x < 0) throw std::runtime_error("bad input");
        return x * 2;
    }
};

class Backup {
public:
    int compute(int x) { return x + 10; }
};

class FaultTolerant {
    Primary p_;
    Backup b_;
public:
    int compute(int x) {
        try { return p_.compute(x); }
        catch (...) { return b_.compute(x); }
    }
};
