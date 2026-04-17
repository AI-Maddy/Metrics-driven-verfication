#include "PerCoreQueue.h"
#include <gtest/gtest.h>

TEST(PerCoreQueue, PushPopPerCore) {
    PerCoreQueue q(4);
    q.push(2, 99);

    int out = 0;
    EXPECT_TRUE(q.pop(2, out));
    EXPECT_EQ(out, 99);
}
