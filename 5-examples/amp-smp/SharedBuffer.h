#pragma once
#include <atomic>
// V&V Example: SMP-safe shared buffer using atomic acquire/release
// Teaches: memory ordering correctness, cache coherency, NUMA latency

class SharedBuffer {
    std::atomic<int> data_;
public:
    void write(int x) { data_.store(x, std::memory_order_release); }
    int read() const  { return data_.load(std::memory_order_acquire); }
};
