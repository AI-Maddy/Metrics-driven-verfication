// ============================================================================
// MODULE: DanglingReference.h
// PITFALL: Dangling Reference
// DOMAIN IMPACT:
//   - Medical: reference to temporary image buffer
//   - Automotive: reference to temporary CAN frame
//   - Robotics: reference to temporary sensor reading
// DESCRIPTION:
//   - Returning a reference to a local variable → UB.
// V&V FOCUS:
//   - Static analysis
//   - Code review
//   - Mutation testing
// ============================================================================

#pragma once

class DanglingReference {
public:
    const int& bad() {
        int x = 99;
        return x; // returning reference to local → UB
    }
};
