#include "UDPParser.h"
#include <gtest/gtest.h>

TEST(UDPParser, ParsesValidPacket) {
    std::vector<uint8_t> d = {0x00, 0x10, 0x00, 0x20, 1, 2, 3};
    UDPParser p;
    auto pkt = p.parse(d);
    EXPECT_EQ(pkt.srcPort, 16);
    EXPECT_EQ(pkt.dstPort, 32);
    EXPECT_EQ(pkt.payload.size(), 3);
}

TEST(UDPParser, RejectsTooSmallPacket) {
    UDPParser p;
    EXPECT_THROW(p.parse({1,2,3}), std::runtime_error);
}
