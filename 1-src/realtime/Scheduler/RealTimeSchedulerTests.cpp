#include "RealTimeScheduler.h"
#include <gtest/gtest.h>

TEST(RealTimeScheduler, ExecutesPeriodicTasks) {
    RealTimeScheduler s;
    int counter = 0;

    s.addTask({0, 10, [&] { counter++; }});

    for (int t = 0; t < 100; t++)
        s.tick(t);

    EXPECT_EQ(counter, 10);
}
