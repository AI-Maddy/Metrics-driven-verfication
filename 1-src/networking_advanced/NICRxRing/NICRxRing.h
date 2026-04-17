// ============================================================================
// MODULE: NICRxRing.h
// DOMAIN: High-Performance Networking (NIC drivers, DPDK)
// USE CASE:
//   - Model a NIC receive ring with lock-free descriptor consumption.
// INDUSTRY EXAMPLES:
//   - DPDK PMDs
//   - AFDX / deterministic Ethernet
//   - Automotive AVB/TSN pipelines
// PURPOSE:
//   - Demonstrates:
//       * Descriptor rings
//       * Lock-free consumer index
//       * Deterministic packet retrieval
// V&V FOCUS:
//   - Wrap-around correctness
//   - Descriptor validity checks
// PITFALLS:
//   - Incorrect index masking
//   - Race conditions with producer (NIC)
// ============================================================================

#pragma once
#include <atomic>
#include <cstdint>
#include <vector>

struct RxDesc {
    const uint8_t* buf;
    uint16_t len;
    std::atomic<bool> ready;
};

class NICRxRing {
    std::vector<RxDesc> ring_;
    size_t mask_;
    std::atomic<size_t> idx_{0};

public:
    explicit NICRxRing(size_t n)
        : ring_(n), mask_(n - 1) {
        for (auto& d : ring_) d.ready.store(false);
    }

    // Simulated NIC producer
    void nicProduce(const uint8_t* buf, uint16_t len, size_t slot) {
        ring_[slot & mask_].buf = buf;
        ring_[slot & mask_].len = len;
        ring_[slot & mask_].ready.store(true, std::memory_order_release);
    }

    // Consumer
    bool consume(const uint8_t*& buf, uint16_t& len) {
        size_t i = idx_.load(std::memory_order_relaxed);
        RxDesc& d = ring_[i & mask_];
        if (!d.ready.load(std::memory_order_acquire))
            return false;

        buf = d.buf;
        len = d.len;
        d.ready.store(false, std::memory_order_release);
        idx_.store(i + 1, std::memory_order_release);
        return true;
    }
};
