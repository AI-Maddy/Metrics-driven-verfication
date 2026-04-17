// ============================================================================
// MODULE: UseAfterFree.h
// PITFALL: Use-After-Free (UAF)
// DOMAIN IMPACT:
//   - Automotive: stale CAN frame pointers
//   - Medical: freed image buffers still referenced
//   - Robotics: freed motion plan still accessed
//   - Avionics: freed navigation matrix reused
// DESCRIPTION:
//   - Demonstrates a classic UAF bug: pointer remains after delete.
//   - This is UNDEFINED BEHAVIOR and must NEVER be executed in production.
// V&V FOCUS:
//   - Static analysis detection
//   - ASAN (Address Sanitizer) detection
//   - Code review training
// ============================================================================

#pragma once
#include <cstddef>

class UseAfterFree {
public:
    int* dangerous() {
        int* p = new int(42);
        delete p;      // memory freed
        return p;      // returning dangling pointer → UB
    }
};
