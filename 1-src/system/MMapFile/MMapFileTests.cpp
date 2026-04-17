#include "MMapFile.h"
#include <gtest/gtest.h>
#include <fstream>

TEST(MMapFile, MapsFile) {
    std::ofstream("mmap_test.txt") << "hello";
    MMapFile m("mmap_test.txt", 5);
    auto* p = static_cast<const char*>(m.data());
    EXPECT_EQ(std::string(p, 5), "hello");
}
