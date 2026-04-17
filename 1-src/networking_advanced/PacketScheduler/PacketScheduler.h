// ============================================================================
// MODULE: PacketScheduler.h
// DOMAIN: TSN (Time-Sensitive Networking), Avionics, Automotive Ethernet
// USE CASE:
//   - Schedule packets into deterministic time slots.
// INDUSTRY EXAMPLES:
//   - TSN traffic shaping
//   - AFDX virtual links
//   - Automotive AVB/TSN pipelines
// PURPOSE:
//   - Demonstrates:
//       * Time-slot scheduling
//       * Deterministic transmission order
// V&V FOCUS:
//   - Slot boundary tests
//   - Ordering correctness
// PITFALLS:
//   - Incorrect slot calculation
//   - Jitter accumulation
// ============================================================================

#pragma once
#include <vector>
#include <cstdint>

struct ScheduledPacket {
    uint64_t slot;
    const uint8_t* data;
    size_t len;
};

class PacketScheduler {
    std::vector<ScheduledPacket> queue_;

public:
    void schedule(const uint8_t* data, size_t len, uint64_t slot) {
        queue_.push_back({slot, data, len});
    }

    // Returns packets in deterministic slot order
    std::vector<ScheduledPacket> flush() {
        std::sort(queue_.begin(), queue_.end(),
                  [](auto& a, auto& b){ return a.slot < b.slot; });
        auto out = queue_;
        queue_.clear();
        return out;
    }
};
