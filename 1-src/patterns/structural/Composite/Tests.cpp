#include <gtest/gtest.h>
#include "Composite.h"

TEST(Composite, FileSize) {
    File f("a.txt", 100);
    EXPECT_EQ(f.size(), 100);
    EXPECT_FALSE(f.isDirectory());
}

TEST(Composite, EmptyDirectorySize) {
    Directory d("root");
    EXPECT_EQ(d.size(), 0);
    EXPECT_TRUE(d.isDirectory());
}

TEST(Composite, DirectorySumChildSizes) {
    auto dir = std::make_unique<Directory>("root");
    dir->add(std::make_unique<File>("a.txt", 100));
    dir->add(std::make_unique<File>("b.txt", 200));
    EXPECT_EQ(dir->size(), 300);
}

TEST(Composite, NestedDirectorySize) {
    auto root = std::make_unique<Directory>("root");
    auto sub  = std::make_unique<Directory>("sub");
    sub->add(std::make_unique<File>("c.txt", 50));
    root->add(std::make_unique<File>("a.txt", 100));
    root->add(std::move(sub));
    EXPECT_EQ(root->size(), 150);
}
