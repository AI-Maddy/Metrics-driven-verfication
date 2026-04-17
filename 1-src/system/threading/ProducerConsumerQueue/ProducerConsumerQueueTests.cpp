#include "ProducerConsumerQueue.h"
#include <gtest/gtest.h>
#include <thread>

TEST(ProducerConsumerQueue, ProducerConsumerWorks) {
    ProducerConsumerQueue<int> q;
    int result = 0;

    std::thread producer([&] {
        q.push(42);
    });

    std::thread consumer([&] {
        result = q.pop();
    });

    producer.join();
    consumer.join();

    EXPECT_EQ(result, 42);
}
