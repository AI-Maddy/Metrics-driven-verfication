// ============================================================================
// MODULE: IntegerOverflow.h
// SANITIZER: UndefinedBehaviorSanitizer (UBSan)
// PITFALL: Signed integer overflow
// DOMAIN IMPACT:
//   - Avionics: overflow in navigation math
//   - Automotive: overflow in speed/accel calculations
//   - Robotics: overflow in kinematics
// PURPOSE:
//   - Demonstrates signed overflow UB.
// V&V FOCUS:
//   - UBSan detection
//   - Boundary tests
//   - Static analysis
// ============================================================================

#pragma once
#include <cstdint>

class IntegerOverflow {
public:
    int dangerous(int a, int b) {
        return a * b; // may overflow → UB
    }
};
