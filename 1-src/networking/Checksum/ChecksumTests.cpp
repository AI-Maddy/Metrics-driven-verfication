#include "Checksum.h"
#include <gtest/gtest.h>

TEST(Checksum, ComputesKnownValue) {
    std::vector<uint8_t> d = {0xAB, 0xCD};
    EXPECT_EQ(Checksum::compute(d), static_cast<uint16_t>(~0xABCD));
}
