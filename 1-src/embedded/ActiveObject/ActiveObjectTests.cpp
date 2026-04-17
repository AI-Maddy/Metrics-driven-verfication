#include "ActiveObject.h"
#include <gtest/gtest.h>
#include <atomic>

TEST(ActiveObject, ExecutesPostedTasks) {
    ActiveObject ao;
    std::atomic<int> counter = 0;

    ao.post([&] { counter++; });
    ao.post([&] { counter++; });

    std::this_thread::sleep_for(std::chrono::milliseconds(20));

    EXPECT_EQ(counter.load(), 2);
}
