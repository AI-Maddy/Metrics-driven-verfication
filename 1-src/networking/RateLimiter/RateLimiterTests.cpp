#include "RateLimiter.h"
#include <gtest/gtest.h>
#include <thread>

TEST(RateLimiter, AllowsAtLeastOne) {
    RateLimiter rl(10, 5);
    EXPECT_TRUE(rl.allow());
}
