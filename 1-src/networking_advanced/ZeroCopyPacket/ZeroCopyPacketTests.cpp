#include "ZeroCopyPacket.h"
#include <gtest/gtest.h>

TEST(ZeroCopyPacket, ReadsAcrossSegments) {
    uint8_t a[2] = {1,2};
    uint8_t b[2] = {3,4};
    ZeroCopyPacket p;
    p.addSegment(a,2);
    p.addSegment(b,2);
    EXPECT_EQ(p.at(3), 4);
}
