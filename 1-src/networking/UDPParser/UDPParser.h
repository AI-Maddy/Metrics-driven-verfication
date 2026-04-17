// ============================================================================
// MODULE: UDPParser.h
// DOMAIN: Networking (Automotive, Robotics, DAQ, Medical)
// USE CASE:
//   - Safely parse a minimal UDP-like packet.
//   - Demonstrates bounds checking and safe extraction.
// INDUSTRY EXAMPLES:
//   - Robotics: UDP command packets
//   - Automotive: Ethernet AVB control packets
//   - DAQ: high-rate UDP sample packets
//   - Medical: telemetry packets
// V&V FOCUS:
//   - Boundary tests
//   - Malformed packet injection
//   - Fuzzing
// PITFALLS:
//   - Blind indexing → buffer overflow
//   - Incorrect length validation
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>
#include <cstdint>

struct ParsedUDP {
    uint16_t srcPort;
    uint16_t dstPort;
    std::vector<uint8_t> payload;
};

class UDPParser {
public:
    ParsedUDP parse(const std::vector<uint8_t>& buf) {
        if (buf.size() < 4)
            throw std::runtime_error("Packet too small");

        ParsedUDP p;
        p.srcPort = (buf[0] << 8) | buf[1];
        p.dstPort = (buf[2] << 8) | buf[3];

        p.payload.assign(buf.begin() + 4, buf.end());
        return p;
    }
};
