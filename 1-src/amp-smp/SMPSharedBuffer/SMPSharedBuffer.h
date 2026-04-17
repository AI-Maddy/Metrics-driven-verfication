// ============================================================================
// MODULE: SMPSharedBuffer.h
// DOMAIN: SMP (Symmetric Multi-Processing)
// USE CASE:
//   - Multiple CPU cores read/write shared data with correct memory ordering.
// INDUSTRY EXAMPLES:
//   - Medical: multi-core CT/MRI reconstruction
//   - Networking: multi-core packet processing
//   - Automotive: GPU/CPU shared frame buffer
//   - Robotics: shared sensor fusion buffer
// PURPOSE:
//   - Demonstrates:
//       * Atomic memory ordering
//       * Release/acquire semantics
//       * Cross-core visibility guarantees
// V&V FOCUS:
//   - Memory ordering tests
//   - Stress tests under multi-core load
//   - TSAN verification
// PITFALLS:
//   - Missing memory fences → stale reads
//   - Incorrect ordering → race conditions
// ============================================================================

#pragma once
#include <atomic>

class SMPSharedBuffer {
    std::atomic<int> data_{0};

public:
    void write(int v) {
        // Release ensures all writes before this are visible to other cores
        data_.store(v, std::memory_order_release);
    }

    int read() const {
        // Acquire ensures we see the latest write
        return data_.load(std::memory_order_acquire);
    }
};
