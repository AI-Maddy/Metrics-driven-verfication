// ============================================================================
// MODULE: DMRCalculator.h
// DOMAIN: Redundancy (Safety-Critical)
// USE CASE:
//   - Perform the same computation twice using two independent implementations.
//   - If results differ → detect divergence and trigger a fault.
// INDUSTRY EXAMPLES:
//   - Medical Imaging: dual reconstruction algorithms for verification.
//   - Avionics: dual flight control computations.
//   - Oil & Gas: dual pressure sensor validation.
//   - DAQ: redundant sensor fusion.
// PURPOSE:
//   - Demonstrates:
//       * Dual-modular redundancy (DMR)
//       * Divergence detection
//       * Safety-critical comparison logic
// V&V FOCUS:
//   - Divergence detection coverage
//   - Fault-injection (force mismatch)
//   - MC/DC on comparison logic
// PITFALLS:
//   - Floating-point comparison issues
//   - Silent divergence if comparison is incorrect
// ============================================================================

#pragma once
#include <stdexcept>

class DMRCalculator {
public:
    int computeA(int x) const {
        return x * 2; // Implementation A
    }

    int computeB(int x) const {
        return x + x; // Implementation B (logically same)
    }

    int compute(int x) const {
        int a = computeA(x);
        int b = computeB(x);

        if (a != b) {
            throw std::runtime_error("DMR divergence detected");
        }
        return a;
    }
};
