// ============================================================================
// MODULE: FileDescriptor.h
// TOPIC: OS Resource Management (POSIX)
// DOMAIN IMPACT:
//   - Automotive: log files, IPC pipes
//   - Robotics: sensor device files
//   - Medical: DICOM file streaming
//   - Networking: sockets
// DESCRIPTION:
//   - Wraps a POSIX file descriptor using RAII.
//   - Ensures no descriptor leaks.
// V&V FOCUS:
//   - Leak detection
//   - Error-path coverage
//   - Lifetime correctness
// PITFALLS:
//   - Forgetting to close FD
//   - Double-close
// ============================================================================

#pragma once
#include <unistd.h>
#include <stdexcept>

class FileDescriptor {
    int fd_ = -1;

public:
    explicit FileDescriptor(int fd) : fd_(fd) {
        if (fd_ < 0) throw std::runtime_error("Invalid FD");
    }

    ~FileDescriptor() {
        if (fd_ >= 0) ::close(fd_);
    }

    FileDescriptor(const FileDescriptor&) = delete;
    FileDescriptor& operator=(const FileDescriptor&) = delete;

    FileDescriptor(FileDescriptor&& other) noexcept : fd_(other.fd_) {
        other.fd_ = -1;
    }

    FileDescriptor& operator=(FileDescriptor&& other) noexcept {
        if (this != &other) {
            if (fd_ >= 0) ::close(fd_);
            fd_ = other.fd_;
            other.fd_ = -1;
        }
        return *this;
    }

    int get() const { return fd_; }
};
