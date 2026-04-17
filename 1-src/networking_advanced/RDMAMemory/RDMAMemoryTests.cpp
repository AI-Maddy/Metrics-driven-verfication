#include "RDMAMemory.h"
#include <gtest/gtest.h>

TEST(RDMAMemory, RegistersAndRetrieves) {
    RDMAMemory m;
    int buf[4];
    uint32_t h = m.registerRegion(buf, sizeof(buf));
    auto r = m.get(h);
    EXPECT_EQ(r.len, sizeof(buf));
}
