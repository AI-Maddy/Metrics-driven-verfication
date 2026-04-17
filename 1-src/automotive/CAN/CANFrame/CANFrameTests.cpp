#include "CANFrame.h"
#include <gtest/gtest.h>

TEST(CANFrame, EncodeDecodeRoundTrip) {
    CANFrame f{0x123, 3, {10,20,30}};
    auto raw = CANCodec::encode(f);
    auto d = CANCodec::decode(raw);
    EXPECT_EQ(d.id, 0x123);
    EXPECT_EQ(d.dlc, 3);
    EXPECT_EQ(d.data[1], 20);
}
