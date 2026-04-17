// ============================================================================
// MODULE: TMRVoter.h
// DOMAIN: Avionics (Fault Tolerance)
// USE CASE:
//   - Vote among three redundant sensor channels.
// INDUSTRY EXAMPLES:
//   - Flight control computers
//   - Air data computers
//   - Engine control units
// PURPOSE:
//   - Demonstrates:
//       * Majority voting
//       * Fault masking
//       * Deterministic logic
// V&V FOCUS:
//   - Fault injection (one channel faulty)
//   - Boundary tests
// PITFALLS:
//   - Incorrect tie handling
//   - Floating-point equality issues
// ============================================================================

#pragma once
#include <algorithm>
#include <array>

class TMRVoter {
public:
    static float vote(float a, float b, float c) {
        std::array<float,3> v{a,b,c};
        std::sort(v.begin(), v.end());
        return v[1]; // median = majority vote
    }
};
