#include "PacketScheduler.h"
#include <gtest/gtest.h>

TEST(PacketScheduler, OrdersBySlot) {
    PacketScheduler s;
    uint8_t a[1]={1}, b[1]={2};
    s.schedule(a,1,10);
    s.schedule(b,1,5);
    auto out = s.flush();
    EXPECT_EQ(out[0].slot, 5);
}
