// ============================================================================
// MODULE: MemoryPool.h
// PERFORMANCE TOPIC: Fast Allocation, Fixed Block Pools
// DOMAIN IMPACT:
//   - Robotics: real-time object creation
//   - Automotive: display pipeline nodes
//   - Medical: reconstruction kernels
//   - Networking: packet buffers
// DESCRIPTION:
//   - Simple fixed-size memory pool for fast allocation.
// V&V FOCUS:
//   - Allocation/deallocation correctness
//   - Fragmentation avoidance
//   - Stress tests
// PITFALLS:
//   - Double free
//   - Out-of-memory handling
// ============================================================================

#pragma once
#include <vector>
#include <cstddef>

class MemoryPool {
    std::vector<char> pool_;
    std::vector<bool> used_;
    size_t blockSize_;

public:
    MemoryPool(size_t blocks, size_t blockSize)
        : pool_(blocks * blockSize),
          used_(blocks, false),
          blockSize_(blockSize) {}

    void* alloc() {
        for (size_t i = 0; i < used_.size(); ++i) {
            if (!used_[i]) {
                used_[i] = true;
                return pool_.data() + i * blockSize_;
            }
        }
        return nullptr; // out of memory
    }

    void free(void* ptr) {
        size_t index = (static_cast<char*>(ptr) - pool_.data()) / blockSize_;
        used_[index] = false;
    }
};
