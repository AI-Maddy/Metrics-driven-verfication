#include "ThreadPool.h"
#include <gtest/gtest.h>
#include <atomic>

TEST(ThreadPool, ExecutesTasks) {
    ThreadPool p(2);
    std::atomic<int> x{0};
    p.submit([&]{ x++; });
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    EXPECT_EQ(x.load(), 1);
}
