#include "RedundantComm.h"
#include <gtest/gtest.h>

TEST(RedundantComm, PrimarySuccess) {
    RedundantComm rc(
        [](auto){ return true; },
        [](auto){ return false; }
    );
    EXPECT_TRUE(rc.send("hello"));
}

TEST(RedundantComm, FallbackToBackup) {
    RedundantComm rc(
        [](auto){ return false; },
        [](auto){ return true; }
    );
    EXPECT_TRUE(rc.send("hello"));
}

TEST(RedundantComm, BothFail) {
    RedundantComm rc(
        [](auto){ return false; },
        [](auto){ return false; }
    );
    EXPECT_FALSE(rc.send("hello"));
}
