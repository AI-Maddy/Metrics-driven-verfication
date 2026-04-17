#include "MemoryFaultInjector.h"
#include <gtest/gtest.h>

TEST(MemoryFaultInjector, PoisonsBuffer) {
    MemoryFaultInjector f;
    f.setFault(MemoryFaultType::POISON);
    std::vector<uint8_t> b(4, 0);
    f.apply(b);
    EXPECT_EQ(b[0], 0xDE);
}
