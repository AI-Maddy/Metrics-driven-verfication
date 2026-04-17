// ============================================================================
// MODULE: CANFrame.h
// DOMAIN: Automotive (Powertrain, Body, ADAS, Diagnostics)
// USE CASE:
//   - Encode/decode an 11-bit CAN frame with up to 8 bytes of data.
// INDUSTRY EXAMPLES:
//   - Vehicle speed, RPM, steering angle, brake pressure
//   - Diagnostics (UDS), body control, HVAC
// PURPOSE:
//   - Demonstrates:
//       * Bitfield packing
//       * Endianness correctness
//       * Safety checks
// V&V FOCUS:
//   - Boundary tests (ID > 0x7FF)
//   - Payload length tests
//   - Known-answer tests
// PITFALLS:
//   - Incorrect bit shifts
//   - Endianness mistakes
// ============================================================================

#pragma once
#include <array>
#include <cstdint>
#include <stdexcept>

struct CANFrame {
    uint16_t id;                 // 11-bit ID
    uint8_t dlc;                 // 0–8
    std::array<uint8_t, 8> data; // payload
};

class CANCodec {
public:
    static CANFrame decode(const std::array<uint8_t, 13>& raw) {
        // raw layout:
        // [0..1] ID (big-endian, 11 bits used)
        // [2]    DLC
        // [3..10] Data bytes
        uint16_t id = (raw[0] << 8) | raw[1];
        if (id > 0x7FF)
            throw std::runtime_error("Invalid CAN ID");

        uint8_t dlc = raw[2];
        if (dlc > 8)
            throw std::runtime_error("Invalid DLC");

        CANFrame f{ id, dlc, {} };
        for (int i = 0; i < dlc; ++i)
            f.data[i] = raw[3 + i];

        return f;
    }

    static std::array<uint8_t, 13> encode(const CANFrame& f) {
        if (f.id > 0x7FF)
            throw std::runtime_error("Invalid CAN ID");
        if (f.dlc > 8)
            throw std::runtime_error("Invalid DLC");

        std::array<uint8_t, 13> raw{};
        raw[0] = (f.id >> 8) & 0xFF;
        raw[1] = f.id & 0xFF;
        raw[2] = f.dlc;

        for (int i = 0; i < f.dlc; ++i)
            raw[3 + i] = f.data[i];

        return raw;
    }
};
