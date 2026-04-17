// ============================================================================
// MODULE: ARINC429Word.h
// DOMAIN: Avionics (ARINC-429 Data Bus)
// USE CASE:
//   - Parse a 32-bit ARINC-429 word into label, SDI, data, SSM.
// INDUSTRY EXAMPLES:
//   - Navigation data
//   - Air data
//   - Engine parameters
// PURPOSE:
//   - Demonstrates:
//       * Bitfield extraction
//       * Parity checking
//       * Deterministic parsing
// V&V FOCUS:
//   - Known-answer tests
//   - Parity error detection
// PITFALLS:
//   - Incorrect bit shifts
//   - Forgetting odd parity rule
// ============================================================================

#pragma once
#include <cstdint>

struct ARINC429Word {
    uint8_t label;
    uint8_t sdi;
    uint32_t data;
    uint8_t ssm;
    bool parityOk;
};

class ARINC429Parser {
public:
    static ARINC429Word parse(uint32_t word) {
        ARINC429Word out;

        out.label = word & 0xFF;
        out.sdi   = (word >> 8) & 0x03;
        out.data  = (word >> 10) & 0x1FFFFF;
        out.ssm   = (word >> 29) & 0x03;

        // Odd parity check
        bool parityBit = (word >> 31) & 1;
        int ones = __builtin_popcount(word & 0x7FFFFFFF);
        out.parityOk = ((ones + parityBit) % 2) == 1;

        return out;
    }
};
