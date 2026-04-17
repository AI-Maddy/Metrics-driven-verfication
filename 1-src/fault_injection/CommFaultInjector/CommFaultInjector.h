// ============================================================================
// MODULE: CommFaultInjector.h
// DOMAIN: Networking, Automotive, Avionics, Robotics
// USE CASE:
//   - Inject communication faults into packet streams.
// FAULT TYPES:
//   - CORRUPT: flip bits
//   - DELAY: hold packets
//   - LOSS: drop packets
//   - DUPLICATE: send twice
// PURPOSE:
//   - Demonstrates:
//       * Deterministic communication fault modeling
//       * Test harness integration
// V&V FOCUS:
//   - Robustness of parsers
//   - Retry logic
//   - Timeout handling
// ============================================================================

#pragma once
#include <vector>
#include <queue>
#include <cstdint>

enum class CommFaultType { NONE, CORRUPT, DELAY, LOSS, DUPLICATE };

class CommFaultInjector {
    CommFaultType type_ = CommFaultType::NONE;
    int param_ = 0;
    std::queue<std::vector<uint8_t>> delayBuf_;

public:
    void setFault(CommFaultType t, int param = 0) {
        type_ = t;
        param_ = param;
    }

    std::vector<std::vector<uint8_t>> apply(const std::vector<uint8_t>& pkt) {
        switch (type_) {
            case CommFaultType::NONE:
                return {pkt};

            case CommFaultType::CORRUPT: {
                auto c = pkt;
                if (!c.empty()) c[0] ^= 0xFF;
                return {c};
            }

            case CommFaultType::LOSS:
                return {}; // drop

            case CommFaultType::DUPLICATE:
                return {pkt, pkt};

            case CommFaultType::DELAY:
                delayBuf_.push(pkt);
                if (delayBuf_.size() >= (size_t)param_) {
                    auto out = delayBuf_.front();
                    delayBuf_.pop();
                    return {out};
                }
                return {};
        }
        return {pkt};
    }
};
