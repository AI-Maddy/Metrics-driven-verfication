// ============================================================================
// MODULE: TMRVoter.h
// DOMAIN: Avionics, Medical, Automotive Safety
// USE CASE:
//   - Three independent computations vote on the correct output.
//   - If one diverges, the majority wins.
// INDUSTRY EXAMPLES:
//   - Avionics: triple flight computers.
//   - Medical: triple radiation dose calculators.
//   - Oil & Gas: triple pressure sensors.
// PURPOSE:
//   - Demonstrates:
//       * Triple-modular redundancy (TMR)
//       * Majority voting logic
//       * Divergence detection
// V&V FOCUS:
//   - All voting paths covered
//   - Fault-injection (one bad value)
//   - MC/DC on voting logic
// PITFALLS:
//   - All three disagree → must detect total divergence
// ============================================================================

#pragma once
#include <stdexcept>

class TMRVoter {
public:
    int vote(int a, int b, int c) const {
        if (a == b || a == c) return a;
        if (b == c) return b;
        throw std::runtime_error("TMR total divergence");
    }
};
