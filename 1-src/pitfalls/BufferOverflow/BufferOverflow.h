// ============================================================================
// MODULE: BufferOverflow.h
// PITFALL: Buffer Overflow
// DOMAIN IMPACT:
//   - Networking: overflowing packet buffers
//   - DAQ: overflowing sample arrays
//   - Automotive: overflowing display buffers
//   - Avionics: overflowing navigation tables
// DESCRIPTION:
//   - Writes past the end of a fixed-size array.
//   - Classic source of crashes and exploits.
// V&V FOCUS:
//   - ASAN detection
//   - Boundary tests
//   - Static analysis
// ============================================================================

#pragma once
#include <cstddef>

class BufferOverflow {
public:
    void overflow() {
        int arr[4] = {1,2,3,4};
        arr[6] = 99; // out-of-bounds write → UB
    }
};
