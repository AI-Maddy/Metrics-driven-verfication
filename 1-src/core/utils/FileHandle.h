#pragma once
#include <cstdio>
#include <stdexcept>

class FileHandle {
    std::FILE* f_ = nullptr;
public:
    FileHandle(const char* path, const char* mode) {
        f_ = std::fopen(path, mode);
        if (!f_) throw std::runtime_error("open failed");
    }
    ~FileHandle() {
        if (f_) std::fclose(f_);
    }

    FileHandle(FileHandle&& other) noexcept : f_(other.f_) {
        other.f_ = nullptr;
    }
    FileHandle& operator=(FileHandle&& other) noexcept {
        if (this != &other) {
            if (f_) std::fclose(f_);
            f_ = other.f_;
            other.f_ = nullptr;
        }
        return *this;
    }

    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;

    std::FILE* get() const { return f_; }
};
