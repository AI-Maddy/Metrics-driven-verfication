/**
 * Integration: Scheduler + DeadlineMonitor (Real-time pipeline)
 *
 * Verifies that the scheduler dispatches tasks and the deadline monitor
 * correctly records misses when tasks overrun.
 */
#include <gtest/gtest.h>
#include <functional>
#include <vector>
#include <chrono>

using Clock = std::chrono::steady_clock;
using us    = std::chrono::microseconds;

// ── Lightweight stubs ─────────────────────────────────────────────────────
struct Task {
    std::function<void()> fn;
    us period;
    us deadline;
    std::string name;
};

class DeadlineMonitor {
    int missCount_ = 0;
public:
    void record(us actual, us deadline) {
        if (actual > deadline) ++missCount_;
    }
    int missCount() const { return missCount_; }
    void reset() { missCount_ = 0; }
};

// Mock scheduler: runs each task once, measures wall time, reports to monitor.
void runOnce(const Task& task, DeadlineMonitor& monitor) {
    auto start = Clock::now();
    task.fn();
    auto elapsed = std::chrono::duration_cast<us>(Clock::now() - start);
    monitor.record(elapsed, task.deadline);
}
// ─────────────────────────────────────────────────────────────────────────

TEST(SchedulerDeadlineIntegration, FastTaskMeetsDeadline) {
    DeadlineMonitor monitor;
    Task fast{"fast", []{ /* no-op */ }, us{10000}, us{1000}};
    runOnce(fast, monitor);
    EXPECT_EQ(monitor.missCount(), 0);
}

TEST(SchedulerDeadlineIntegration, SlowTaskMissesDeadline) {
    DeadlineMonitor monitor;
    Task slow{"slow",
        []{ std::this_thread::sleep_for(us{5000}); },  // 5 ms
        us{10000}, us{1000}};  // deadline 1 ms
    runOnce(slow, monitor);
    EXPECT_GE(monitor.missCount(), 1);
}

TEST(SchedulerDeadlineIntegration, MultipleTasksMissCountAccumulates) {
    DeadlineMonitor monitor;
    for (int i = 0; i < 3; ++i) {
        Task slow{"slow",
            []{ std::this_thread::sleep_for(us{5000}); },
            us{10000}, us{1000}};
        runOnce(slow, monitor);
    }
    EXPECT_EQ(monitor.missCount(), 3);
}

TEST(SchedulerDeadlineIntegration, ResetClearsMissCount) {
    DeadlineMonitor monitor;
    Task slow{"slow",
        []{ std::this_thread::sleep_for(us{5000}); },
        us{10000}, us{1000}};
    runOnce(slow, monitor);
    monitor.reset();
    EXPECT_EQ(monitor.missCount(), 0);
}

// Missing thread include — add at top
#include <thread>
