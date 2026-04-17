#include "RetryBackoff.h"
#include <gtest/gtest.h>

TEST(RetryBackoff, SucceedsAfterRetries) {
    RetryBackoff rb;
    int attempts = 0;

    auto func = [&]() {
        attempts++;
        return attempts == 3;
    };

    EXPECT_TRUE(rb.run(func, 5, std::chrono::milliseconds(1)));
}
