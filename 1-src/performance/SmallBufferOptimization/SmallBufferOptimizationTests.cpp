#include "SmallBufferOptimization.h"
#include <gtest/gtest.h>

TEST(SBO, SmallStringInline) {
    SmallString s("hello");
    EXPECT_EQ(s.str(), "hello");
}

TEST(SBO, LargeStringHeap) {
    SmallString s("this string is definitely longer than sixteen chars");
    EXPECT_EQ(s.str(), "this string is definitely longer than sixteen chars");
}
