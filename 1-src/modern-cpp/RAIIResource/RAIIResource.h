// ============================================================================
// MODULE: RAIIResource.h
// DOMAIN: Modern C++ (Networking, Medical, Robotics, Automotive)
// USE CASE:
//   - Manage a resource (file, socket, handle) safely using RAII.
// INDUSTRY EXAMPLES:
//   - Networking: RAII socket wrapper
//   - Medical: RAII file handle for DICOM images
//   - Robotics: RAII serial port for motor drivers
//   - Automotive: RAII CAN bus handle
// PURPOSE:
//   - Demonstrates:
//       * RAII (Resource Acquisition Is Initialization)
//       * Automatic cleanup
//       * Exception safety
// V&V FOCUS:
//   - Resource leak detection
//   - Exception safety tests
//   - Lifetime correctness
// PITFALLS:
//   - Forgetting to delete copy constructor → double free
//   - Missing move semantics → performance issues
// ============================================================================

#pragma once
#include <cstdio>
#include <stdexcept>

class RAIIFile {
    FILE* f_ = nullptr;

public:
    explicit RAIIFile(const char* path, const char* mode) {
        f_ = std::fopen(path, mode);
        if (!f_) throw std::runtime_error("Failed to open file");
    }

    ~RAIIFile() {
        if (f_) std::fclose(f_);
    }

    // Non-copyable
    RAIIFile(const RAIIFile&) = delete;
    RAIIFile& operator=(const RAIIFile&) = delete;

    // Movable
    RAIIFile(RAIIFile&& other) noexcept : f_(other.f_) {
        other.f_ = nullptr;
    }

    RAIIFile& operator=(RAIIFile&& other) noexcept {
        if (this != &other) {
            if (f_) std::fclose(f_);
            f_ = other.f_;
            other.f_ = nullptr;
        }
        return *this;
    }

    FILE* get() const { return f_; }
};
