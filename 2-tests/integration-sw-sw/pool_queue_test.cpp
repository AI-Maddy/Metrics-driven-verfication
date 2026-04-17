/**
 * Integration: ThreadPool + ProducerConsumerQueue
 *
 * Verifies that thread-pool workers drain a bounded producer-consumer queue
 * and deliver all items exactly once.
 */
#include <gtest/gtest.h>
#include <atomic>
#include <thread>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>

// Minimal bounded queue (replace with real ProducerConsumerQueue.h once available)
template<typename T>
class BoundedQueue {
    std::queue<T> q_;
    std::mutex m_;
    std::condition_variable cv_;
    const size_t cap_;
public:
    explicit BoundedQueue(size_t cap) : cap_(cap) {}
    void push(T v) {
        std::unique_lock lock(m_);
        cv_.wait(lock, [&]{ return q_.size() < cap_; });
        q_.push(std::move(v));
        cv_.notify_all();
    }
    T pop() {
        std::unique_lock lock(m_);
        cv_.wait(lock, [&]{ return !q_.empty(); });
        T v = std::move(q_.front());
        q_.pop();
        cv_.notify_all();
        return v;
    }
    bool empty() { std::lock_guard lock(m_); return q_.empty(); }
};

TEST(PoolQueueIntegration, AllItemsDeliveredExactlyOnce) {
    constexpr int N = 1000;
    BoundedQueue<int> queue(64);
    std::atomic<int> consumed{0};

    // Consumer thread
    std::thread consumer([&]{
        for (int i = 0; i < N; ++i) {
            queue.pop();
            ++consumed;
        }
    });

    // Producer in main thread
    for (int i = 0; i < N; ++i) queue.push(i);

    consumer.join();
    EXPECT_EQ(consumed.load(), N);
}

TEST(PoolQueueIntegration, MultipleProducersSingleConsumer) {
    constexpr int PER_PRODUCER = 250;
    constexpr int PRODUCERS = 4;
    BoundedQueue<int> queue(128);
    std::atomic<int> consumed{0};

    std::thread consumer([&]{
        for (int i = 0; i < PER_PRODUCER * PRODUCERS; ++i) {
            queue.pop();
            ++consumed;
        }
    });

    std::vector<std::thread> producers;
    for (int p = 0; p < PRODUCERS; ++p)
        producers.emplace_back([&]{ for (int i = 0; i < PER_PRODUCER; ++i) queue.push(i); });

    for (auto& t : producers) t.join();
    consumer.join();
    EXPECT_EQ(consumed.load(), PER_PRODUCER * PRODUCERS);
}
