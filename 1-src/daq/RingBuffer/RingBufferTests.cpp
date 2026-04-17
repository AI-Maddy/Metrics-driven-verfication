#include "RingBuffer.h"
#include <gtest/gtest.h>

TEST(RingBuffer, PushPopWorks) {
    RingBuffer<int, 4> rb;
    EXPECT_TRUE(rb.push(10));
    int x;
    EXPECT_TRUE(rb.pop(x));
    EXPECT_EQ(x, 10);
}
