#include "SecurePacketParser.h"
#include <gtest/gtest.h>

TEST(SecurePacketParser, ParsesValidPacket) {
    std::vector<uint8_t> d = {1, 0, 2, 10, 20};
    SecurePacketParser p;
    auto pkt = p.parse(d);
    EXPECT_EQ(pkt.version, 1);
    EXPECT_EQ(pkt.payload.size(), 2);
}

TEST(SecurePacketParser, RejectsBadLength) {
    std::vector<uint8_t> d = {1, 0, 5, 10, 20};
    SecurePacketParser p;
    EXPECT_THROW(p.parse(d), std::runtime_error);
}
