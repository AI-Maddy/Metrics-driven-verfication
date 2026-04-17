#include "ZeroCopyFrame.h"
#include <gtest/gtest.h>

TEST(ZeroCopyFrame, AccessesCorrectElement) {
    float buf[6] = {1,2,3,4,5,6}; // 2 channels × 3 samples
    ZeroCopyFrame f(buf, 2, 3);
    EXPECT_EQ(f.at(1,2), 6);
}
