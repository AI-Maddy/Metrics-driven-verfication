#include "MemoryPool.h"
#include <gtest/gtest.h>

TEST(MemoryPool, AllocAndFree) {
    MemoryPool p(10, 32);
    void* a = p.alloc();
    EXPECT_NE(a, nullptr);
    p.free(a);
    void* b = p.alloc();
    EXPECT_NE(b, nullptr);
}
