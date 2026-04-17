// ============================================================================
// MODULE: HeapOverflow.h
// SANITIZER: AddressSanitizer (ASan)
// PITFALL: Heap buffer overflow
// DOMAIN IMPACT:
//   - Automotive: overflowing CAN/LIN buffers
//   - Robotics: overflowing sensor arrays
//   - Medical: overflowing image buffers
//   - DAQ: overflowing sample windows
// PURPOSE:
//   - Demonstrates a classic heap overflow bug.
//   - DO NOT EXECUTE in production or tests.
// V&V FOCUS:
//   - ASan detection
//   - Static analysis
//   - Code review training
// ============================================================================

#pragma once
#include <cstddef>

class HeapOverflow {
public:
    void dangerous() {
        int* p = new int[4];
        p[5] = 123; // heap overflow → ASan catches
        delete[] p;
    }
};
