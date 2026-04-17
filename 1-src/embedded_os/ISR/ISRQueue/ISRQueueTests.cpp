#include "ISRQueue.h"
#include <gtest/gtest.h>

TEST(ISRQueue, PushPopWorks) {
    ISRQueue<int, 4> q;
    EXPECT_TRUE(q.isrPush(7));
    int x;
    EXPECT_TRUE(q.pop(x));
    EXPECT_EQ(x, 7);
}
