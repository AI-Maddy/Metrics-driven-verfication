// ============================================================================
// MODULE: MemoryFaultInjector.h
// DOMAIN: Safety-Critical Systems (Avionics, Automotive, Medical)
// USE CASE:
//   - Inject memory faults into buffers.
// FAULT TYPES:
//   - BIT_FLIP: flip random bits
//   - POISON: fill with 0xDEADBEEF pattern
//   - CORRUPT_REGION: overwrite a region
// PURPOSE:
//   - Demonstrates:
//       * Memory corruption simulation
//       * Deterministic fault patterns
// V&V FOCUS:
//   - Safety mechanism validation
//   - CRC/checksum detection
//   - Redundancy checks
// ============================================================================

#pragma once
#include <vector>
#include <cstdint>
#include <random>

enum class MemoryFaultType { NONE, BIT_FLIP, POISON, CORRUPT_REGION };

class MemoryFaultInjector {
    MemoryFaultType type_ = MemoryFaultType::NONE;
    size_t param_ = 0;
    std::mt19937 rng_{999};

public:
    void setFault(MemoryFaultType t, size_t param = 0) {
        type_ = t;
        param_ = param;
    }

    void apply(std::vector<uint8_t>& buf) {
        switch (type_) {
            case MemoryFaultType::NONE:
                return;

            case MemoryFaultType::BIT_FLIP: {
                if (buf.empty()) return;
                std::uniform_int_distribution<size_t> dist(0, buf.size() - 1);
                size_t idx = dist(rng_);
                buf[idx] ^= 0xFF;
                return;
            }

            case MemoryFaultType::POISON:
                for (auto& b : buf) b = 0xDE;
                return;

            case MemoryFaultType::CORRUPT_REGION:
                for (size_t i = 0; i < param_ && i < buf.size(); ++i)
                    buf[i] = 0xAA;
                return;
        }
    }
};
