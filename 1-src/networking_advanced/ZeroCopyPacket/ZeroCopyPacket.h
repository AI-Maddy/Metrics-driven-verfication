// ============================================================================
// MODULE: ZeroCopyPacket.h
// DOMAIN: High-Performance Networking (RDMA, DPDK-style)
// USE CASE:
//   - Represent a packet using scatter-gather buffers without copying.
// INDUSTRY EXAMPLES:
//   - Autonomous vehicle Ethernet pipelines
//   - Robotics real-time command channels
//   - HPC / RDMA verbs
// PURPOSE:
//   - Demonstrates:
//       * Zero-copy packet representation
//       * Scatter-gather I/O
//       * Deterministic memory layout
// V&V FOCUS:
//   - Boundary tests
//   - Segment indexing correctness
// PITFALLS:
//   - Incorrect offset calculation
//   - Misaligned access
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>

struct Segment {
    const uint8_t* ptr;
    size_t len;
};

class ZeroCopyPacket {
    std::vector<Segment> segs_;

public:
    void addSegment(const uint8_t* p, size_t len) {
        segs_.push_back({p, len});
    }

    uint8_t at(size_t idx) const {
        size_t off = 0;
        for (auto& s : segs_) {
            if (idx < off + s.len)
                return s.ptr[idx - off];
            off += s.len;
        }
        throw std::runtime_error("Out of bounds");
    }

    size_t size() const {
        size_t total = 0;
        for (auto& s : segs_) total += s.len;
        return total;
    }
};
