// ============================================================================
// MODULE: SharedMemory.h
// TOPIC: Interprocess Communication (IPC)
// DOMAIN IMPACT:
//   - Automotive: shared display buffers
//   - Robotics: shared sensor frames
//   - Medical: shared reconstruction buffers
//   - DAQ: shared sample buffers
// DESCRIPTION:
//   - Wraps POSIX shared memory (shm_open + mmap).
// V&V FOCUS:
//   - Correct creation/cleanup
//   - Multi-process tests
//   - Boundary tests
// PITFALLS:
//   - Forgetting shm_unlink
//   - Incorrect permissions
// ============================================================================

#pragma once
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdexcept>

class SharedMemory {
    int fd_ = -1;
    void* addr_ = nullptr;
    size_t size_ = 0;
    std::string name_;

public:
    SharedMemory(const std::string& name, size_t size)
        : size_(size), name_(name) {

        fd_ = shm_open(name.c_str(), O_CREAT | O_RDWR, 0666);
        if (fd_ < 0) throw std::runtime_error("shm_open failed");

        if (ftruncate(fd_, size_) < 0)
            throw std::runtime_error("ftruncate failed");

        addr_ = mmap(nullptr, size_, PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0);
        if (addr_ == MAP_FAILED)
            throw std::runtime_error("mmap failed");
    }

    ~SharedMemory() {
        if (addr_) munmap(addr_, size_);
        if (fd_ >= 0) close(fd_);
        shm_unlink(name_.c_str());
    }

    void* data() { return addr_; }
    size_t size() const { return size_; }
};
