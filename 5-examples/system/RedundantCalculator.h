#pragma once
#include <stdexcept>
// V&V Example: dual-modular redundancy (DMR)
// Teaches: redundancy coverage, mismatch detection, fault-injection

class RedundantCalculator {
public:
    int compute(int x) {
        int a = computeA(x);
        int b = computeB(x);
        if (a != b) throw std::runtime_error("divergence");
        return a;
    }
private:
    int computeA(int x) { return x * 2; }
    int computeB(int x) { return x * 2; }
};
