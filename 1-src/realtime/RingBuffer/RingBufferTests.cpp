#include "RingBuffer.h"
#include <gtest/gtest.h>

TEST(RingBuffer, PushPopWorks) {
    RingBuffer<8> rb;
    rb.pushISR(42);
    int out = 0;
    EXPECT_TRUE(rb.pop(out));
    EXPECT_EQ(out, 42);
}
