// ============================================================================
// MODULE: UninitializedUse.h
// SANITIZER: MemorySanitizer (MSan)
// PITFALL: Using uninitialized stack memory
// DOMAIN IMPACT:
//   - Medical: uninitialized pixel buffers
//   - Robotics: uninitialized sensor structs
//   - Automotive: uninitialized calibration data
// PURPOSE:
//   - Demonstrates uninitialized read.
// V&V FOCUS:
//   - MSan detection
//   - Static analysis
// ============================================================================

#pragma once

class UninitializedUse {
public:
    int dangerous() {
        int x;      // uninitialized
        return x;   // MSan flags this
    }
};
