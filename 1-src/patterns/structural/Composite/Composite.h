#pragma once
#include <memory>
#include <vector>
#include <string>

// Composite pattern — treat individual objects and compositions uniformly.
// Teaches: recursive tree structure, uniform interface, leaf vs composite.

class FileSystemNode {
public:
    virtual ~FileSystemNode() = default;
    virtual std::string name() const = 0;
    virtual int size() const = 0;      // size in bytes (or sum for directories)
    virtual bool isDirectory() const = 0;
};

class File : public FileSystemNode {
    std::string name_;
    int size_;
public:
    File(std::string n, int sz) : name_(std::move(n)), size_(sz) {}
    std::string name()  const override { return name_; }
    int size()          const override { return size_; }
    bool isDirectory()  const override { return false; }
};

class Directory : public FileSystemNode {
    std::string name_;
    std::vector<std::unique_ptr<FileSystemNode>> children_;
public:
    explicit Directory(std::string n) : name_(std::move(n)) {}

    void add(std::unique_ptr<FileSystemNode> child) {
        children_.push_back(std::move(child));
    }

    std::string name()  const override { return name_; }
    bool isDirectory()  const override { return true; }
    int size() const override {
        int total = 0;
        for (const auto& c : children_) total += c->size();
        return total;
    }
    int childCount() const { return static_cast<int>(children_.size()); }
};
