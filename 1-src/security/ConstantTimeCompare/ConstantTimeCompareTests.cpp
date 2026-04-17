#include "ConstantTimeCompare.h"
#include <gtest/gtest.h>

TEST(ConstantTimeCompare, MatchesEqualStrings) {
    EXPECT_TRUE(ConstantTimeCompare::equal("abc", "abc"));
}

TEST(ConstantTimeCompare, RejectsDifferentStrings) {
    EXPECT_FALSE(ConstantTimeCompare::equal("abc", "abd"));
}
