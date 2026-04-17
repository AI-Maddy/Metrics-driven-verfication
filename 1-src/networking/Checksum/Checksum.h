// ============================================================================
// MODULE: Checksum.h
// DOMAIN: Networking (Automotive, Avionics, Robotics)
// USE CASE:
//   - Compute 16-bit Internet checksum.
// INDUSTRY EXAMPLES:
//   - Automotive: SOME/IP, UDP checksums
//   - Avionics: AFDX frame validation
//   - Robotics: telemetry integrity checks
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests (odd length)
//   - Mutation testing
// PITFALLS:
//   - Incorrect carry handling
//   - Forgetting to fold 32-bit sum
// ============================================================================

#pragma once
#include <vector>
#include <cstdint>

class Checksum {
public:
    static uint16_t compute(const std::vector<uint8_t>& data) {
        uint32_t sum = 0;

        for (size_t i = 0; i < data.size(); i += 2) {
            uint16_t word = data[i] << 8;
            if (i + 1 < data.size())
                word |= data[i + 1];
            sum += word;
        }

        // Fold carries
        while (sum >> 16)
            sum = (sum & 0xFFFF) + (sum >> 16);

        return static_cast<uint16_t>(~sum);
    }
};
