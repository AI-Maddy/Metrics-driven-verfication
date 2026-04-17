#include "CooperativeScheduler.h"
#include <gtest/gtest.h>

TEST(CooperativeScheduler, RunsTasksInOrder) {
    CooperativeScheduler s;
    int x = 0;
    s.addTask([&]{ x = 1; });
    s.addTask([&]{ x = 2; });
    s.runOnce();
    EXPECT_EQ(x, 2);
}
