// ============================================================================
// MODULE: ReaderWriterCache.h
// DOMAIN: Multithreading (Networking, Medical Imaging, Automotive Displays)
// USE CASE:
//   - Many readers, few writers.
//   - Readers must not block each other.
// INDUSTRY EXAMPLES:
//   - Networking: routing table cache
//   - Medical: image tile cache
//   - Automotive: display frame cache
// PURPOSE:
//   - Demonstrates:
//       * Reader-writer lock pattern
//       * Shared read, exclusive write
// V&V FOCUS:
//   - Race detection
//   - Deadlock detection
//   - Stress testing with mixed read/write
// PITFALLS:
//   - Writer starvation
//   - Incorrect lock ordering
// ============================================================================

#pragma once
#include <shared_mutex>
#include <unordered_map>

class ReaderWriterCache {
    mutable std::shared_mutex m_;
    std::unordered_map<int, int> cache_;

public:
    void write(int key, int value) {
        std::unique_lock lock(m_);
        cache_[key] = value;
    }

    int read(int key) const {
        std::shared_lock lock(m_);
        auto it = cache_.find(key);
        return (it != cache_.end()) ? it->second : -1;
    }
};
