#include "NUMAAllocator.h"
#include <gtest/gtest.h>

TEST(NUMAAllocator, AllocatesWithNodeTag) {
    NUMAAllocator a;
    auto v = a.allocate(100, 2);
    EXPECT_EQ(v[0], 2);
}
