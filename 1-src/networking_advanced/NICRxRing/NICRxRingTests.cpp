#include "NICRxRing.h"
#include <gtest/gtest.h>

TEST(NICRxRing, ConsumesProducedPacket) {
    NICRxRing r(8);
    uint8_t buf[3] = {9,8,7};
    r.nicProduce(buf,3,0);
    const uint8_t* out;
    uint16_t len;
    EXPECT_TRUE(r.consume(out,len));
    EXPECT_EQ(len,3);
}
