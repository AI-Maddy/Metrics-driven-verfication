// ============================================================================
// MODULE: NUMAAllocator.h
// DOMAIN: High-Performance Computing (Medical, Oil & Gas, Avionics)
// USE CASE:
//   - Allocate memory close to the CPU core that will use it.
// INDUSTRY EXAMPLES:
//   - Medical: 3D volume reconstruction (huge datasets)
//   - Oil & Gas: seismic data processing
//   - Avionics: large navigation matrices
// PURPOSE:
//   - Demonstrates:
//       * NUMA-aware design (simulated)
//       * Per-node allocation strategy
//       * Local vs remote memory access
// V&V FOCUS:
//   - Correct node selection
//   - Performance profiling
//   - Stress tests with large allocations
// PITFALLS:
//   - Incorrect node mapping → performance collapse
//   - Fragmentation
// ============================================================================

#pragma once
#include <vector>
#include <cstddef>

class NUMAAllocator {
public:
    // Simulated NUMA allocation: in real systems, use libnuma or OS APIs.
    std::vector<int> allocate(size_t size, int numaNode) {
        // For teaching: we simply tag the node in the first element.
        std::vector<int> v(size + 1);
        v[0] = numaNode; // metadata
        return v;
    }
};
