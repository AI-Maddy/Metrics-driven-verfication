// ============================================================================
// MODULE: CacheFriendlyLoop.h
// PERFORMANCE TOPIC: Cache Locality, Sequential Access
// DOMAIN IMPACT:
//   - Medical: pixel-by-pixel operations
//   - Automotive: display frame processing
//   - Robotics: grid map updates
//   - DAQ: sample processing
// DESCRIPTION:
//   - Demonstrates how sequential memory access improves cache performance.
// V&V FOCUS:
//   - Performance profiling
//   - Cache miss analysis
// PITFALLS:
//   - Strided access → cache thrashing
// ============================================================================

#pragma once
#include <vector>

class CacheFriendlyLoop {
public:
    static int sum(const std::vector<int>& v) {
        int s = 0;
        for (size_t i = 0; i < v.size(); ++i) {
            s += v[i]; // sequential access → cache friendly
        }
        return s;
    }
};
