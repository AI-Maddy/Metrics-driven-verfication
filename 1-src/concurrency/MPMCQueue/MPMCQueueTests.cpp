#include "MPMCQueue.h"
#include <gtest/gtest.h>

TEST(MPMCQueue, EnqueueDequeue) {
    MPMCQueue<int> q(8);
    EXPECT_TRUE(q.enqueue(42));
    int x;
    EXPECT_TRUE(q.dequeue(x));
    EXPECT_EQ(x, 42);
}
