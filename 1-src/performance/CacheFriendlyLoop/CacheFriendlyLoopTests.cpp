#include "CacheFriendlyLoop.h"
#include <gtest/gtest.h>

TEST(CacheFriendlyLoop, ComputesSum) {
    std::vector<int> v(1000, 1);
    EXPECT_EQ(CacheFriendlyLoop::sum(v), 1000);
}
