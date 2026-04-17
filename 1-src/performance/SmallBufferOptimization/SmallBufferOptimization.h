// ============================================================================
// MODULE: SmallBufferOptimization.h
// PERFORMANCE TOPIC: Avoiding Heap Allocations
// DOMAIN IMPACT:
//   - Automotive: UI strings
//   - Robotics: log messages
//   - Networking: small packet headers
// DESCRIPTION:
//   - Demonstrates a simplified SBO: small strings stored inline.
// V&V FOCUS:
//   - No heap allocation for small strings
//   - Correct fallback to heap for large strings
// PITFALLS:
//   - Incorrect size thresholds
//   - Dangling pointers if not careful
// ============================================================================

#pragma once
#include <cstring>
#include <string>

class SmallString {
    static constexpr size_t SMALL = 16;
    char small_[SMALL];
    std::string* heap_ = nullptr;
    bool usingHeap_ = false;

public:
    SmallString(const std::string& s) {
        if (s.size() < SMALL) {
            std::memcpy(small_, s.c_str(), s.size() + 1);
        } else {
            heap_ = new std::string(s);
            usingHeap_ = true;
        }
    }

    ~SmallString() {
        if (usingHeap_) delete heap_;
    }

    std::string str() const {
        return usingHeap_ ? *heap_ : std::string(small_);
    }
};
