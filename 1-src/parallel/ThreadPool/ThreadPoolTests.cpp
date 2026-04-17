#include "ThreadPool.h"
#include <gtest/gtest.h>
#include <atomic>

TEST(ThreadPool, ExecutesTasks) {
    ThreadPool pool(4);
    std::atomic<int> counter = 0;

    for (int i = 0; i < 100; ++i) {
        pool.submit([&] { counter++; });
    }

    // Give tasks time to finish
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    EXPECT_EQ(counter.load(), 100);
}
