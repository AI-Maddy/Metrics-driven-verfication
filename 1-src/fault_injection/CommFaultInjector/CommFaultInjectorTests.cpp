#include "CommFaultInjector.h"
#include <gtest/gtest.h>

TEST(CommFaultInjector, CorruptsPacket) {
    CommFaultInjector f;
    f.setFault(CommFaultType::CORRUPT);
    auto out = f.apply({1,2,3});
    EXPECT_EQ(out[0][0], (uint8_t)(1 ^ 0xFF));
}
