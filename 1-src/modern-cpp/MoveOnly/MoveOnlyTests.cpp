#include "MoveOnly.h"
#include <gtest/gtest.h>

TEST(MoveOnly, MoveTransfersData) {
    MoveOnlyBuffer b1(10);
    MoveOnlyBuffer b2(std::move(b1));
    EXPECT_EQ(b2.size(), 10);
    EXPECT_EQ(b1.size(), 0);
}
