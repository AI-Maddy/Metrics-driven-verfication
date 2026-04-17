// ============================================================================
// MODULE: DTCStore.h
// DOMAIN: Automotive Diagnostics (UDS, OBD-II)
// USE CASE:
//   - Store and retrieve diagnostic trouble codes.
// INDUSTRY EXAMPLES:
//   - Powertrain faults (P0xxx)
//   - Body faults (B0xxx)
//   - Chassis faults (C0xxx)
// PURPOSE:
//   - Demonstrates:
//       * Persistent fault storage
//       * Duplicate suppression
//       * Query interface
// V&V FOCUS:
//   - Boundary tests
//   - Duplicate handling
//   - Clear/reset behavior
// PITFALLS:
//   - Unbounded growth
//   - Incorrect duplicate detection
// ============================================================================

#pragma once
#include <vector>
#include <algorithm>

class DTCStore {
    std::vector<uint32_t> dtcs_;

public:
    void add(uint32_t code) {
        if (std::find(dtcs_.begin(), dtcs_.end(), code) == dtcs_.end())
            dtcs_.push_back(code);
    }

    void clear() {
        dtcs_.clear();
    }

    const std::vector<uint32_t>& list() const {
        return dtcs_;
    }
};
