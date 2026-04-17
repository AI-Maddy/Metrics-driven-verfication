// ============================================================================
// MODULE: RDMAMemory.h
// DOMAIN: RDMA, HPC, Zero-Copy Networking
// USE CASE:
//   - Simulate memory registration for zero-copy NIC access.
// INDUSTRY EXAMPLES:
//   - InfiniBand verbs
//   - RoCE
//   - High-speed DAQ over RDMA
// PURPOSE:
//   - Demonstrates:
//       * Pinned memory registration
//       * Handle-based access
// V&V FOCUS:
//   - Registration lifetime
//   - Handle validity
// PITFALLS:
//   - Dangling registrations
//   - Double-free
// ============================================================================

#pragma once
#include <unordered_map>
#include <cstdint>
#include <stdexcept>

class RDMAMemory {
    struct Region {
        void* ptr;
        size_t len;
    };

    std::unordered_map<uint32_t, Region> regions_;
    uint32_t nextHandle_ = 1;

public:
    uint32_t registerRegion(void* ptr, size_t len) {
        uint32_t h = nextHandle_++;
        regions_[h] = {ptr, len};
        return h;
    }

    Region get(uint32_t h) const {
        auto it = regions_.find(h);
        if (it == regions_.end())
            throw std::runtime_error("Invalid handle");
        return it->second;
    }

    void unregisterRegion(uint32_t h) {
        regions_.erase(h);
    }
};
