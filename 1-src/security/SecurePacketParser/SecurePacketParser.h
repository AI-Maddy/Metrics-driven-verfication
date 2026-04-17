// ============================================================================
// MODULE: SecurePacketParser.h
// SECURITY RISK: Buffer Overflow, Malformed Packets
// DOMAIN IMPACT:
//   - Networking: firewall, router, telemetry
//   - Automotive: secure CAN/LIN gateway
//   - Avionics: ARINC/AFDX packet validation
//   - Medical: secure telemetry packets
// DESCRIPTION:
//   - Validates packet size before parsing.
//   - Prevents buffer overflows and malformed packet crashes.
// V&V FOCUS:
//   - Fuzzing
//   - Boundary tests
//   - Malformed packet injection
// PITFALLS:
//   - Incorrect length checks
//   - Signed/unsigned mismatch
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>

struct SecurePacket {
    uint8_t version;
    uint16_t length;
    std::vector<uint8_t> payload;
};

class SecurePacketParser {
public:
    SecurePacket parse(const std::vector<uint8_t>& data) {
        if (data.size() < 3)
            throw std::runtime_error("Packet too small");

        SecurePacket p;
        p.version = data[0];
        p.length = (data[1] << 8) | data[2];

        if (p.length != data.size() - 3)
            throw std::runtime_error("Length mismatch");

        p.payload.assign(data.begin() + 3, data.end());
        return p;
    }
};
