// ============================================================================
// MODULE: MMapFile.h
// TOPIC: Memory-Mapped I/O
// DOMAIN IMPACT:
//   - Medical: huge image slices
//   - Oil & Gas: seismic volumes
//   - Automotive: map tiles
//   - Robotics: large grid maps
// DESCRIPTION:
//   - Wraps mmap/munmap safely.
// V&V FOCUS:
//   - Boundary tests
//   - Error-path coverage
//   - Lifetime correctness
// PITFALLS:
//   - Forgetting munmap
//   - Incorrect length
// ============================================================================

#pragma once
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdexcept>

class MMapFile {
    void* addr_ = nullptr;
    size_t len_ = 0;

public:
    MMapFile(const char* path, size_t len) : len_(len) {
        int fd = ::open(path, O_RDONLY);
        if (fd < 0) throw std::runtime_error("open failed");

        addr_ = ::mmap(nullptr, len_, PROT_READ, MAP_PRIVATE, fd, 0);
        ::close(fd);

        if (addr_ == MAP_FAILED)
            throw std::runtime_error("mmap failed");
    }

    ~MMapFile() {
        if (addr_) ::munmap(addr_, len_);
    }

    const void* data() const { return addr_; }
    size_t size() const { return len_; }
};
