// ============================================================================
// MODULE: MoveOnly.h
// DOMAIN: Modern C++ (DAQ, Networking, Robotics)
// USE CASE:
//   - Represent a resource that cannot be copied but can be moved.
// INDUSTRY EXAMPLES:
//   - DAQ: move-only sample buffers
//   - Networking: move-only packet buffers
//   - Robotics: move-only sensor frames
// PURPOSE:
//   - Demonstrates:
//       * Move semantics
//       * Ownership transfer
//       * Non-copyable design
// V&V FOCUS:
//   - Move correctness
//   - No accidental copies
//   - Lifetime correctness
// PITFALLS:
//   - Forgetting noexcept → performance degradation
//   - Dangling pointers after move
// ============================================================================

#pragma once
#include <vector>

class MoveOnlyBuffer {
    std::vector<int> data_;

public:
    MoveOnlyBuffer() = default;
    explicit MoveOnlyBuffer(size_t n) : data_(n) {}

    // Non-copyable
    MoveOnlyBuffer(const MoveOnlyBuffer&) = delete;
    MoveOnlyBuffer& operator=(const MoveOnlyBuffer&) = delete;

    // Movable
    MoveOnlyBuffer(MoveOnlyBuffer&& other) noexcept
        : data_(std::move(other.data_)) {}

    MoveOnlyBuffer& operator=(MoveOnlyBuffer&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
        }
        return *this;
    }

    size_t size() const { return data_.size(); }
};
