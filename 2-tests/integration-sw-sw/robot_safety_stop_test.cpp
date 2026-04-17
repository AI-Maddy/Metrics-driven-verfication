/**
 * Integration: ObstacleDetector → MotionQueue (Robotics safety stop)
 *
 * Verifies that a BLOCKED obstacle detection causes the motion queue to abort
 * immediately, leaving no pending commands.
 */
#include <gtest/gtest.h>
#include <queue>
#include <string>

// ── Lightweight stubs ─────────────────────────────────────────────────────
enum class ObstacleStatus { FREE, WARNING, BLOCKED };

ObstacleStatus detectObstacle(float distanceM) {
    if (distanceM > 1.0f) return ObstacleStatus::FREE;
    if (distanceM > 0.3f) return ObstacleStatus::WARNING;
    return ObstacleStatus::BLOCKED;
}

struct MotionCommand { std::string description; };

class MotionQueue {
    std::queue<MotionCommand> q_;
    bool aborted_ = false;
public:
    bool enqueue(MotionCommand cmd) {
        if (aborted_) return false;
        q_.push(std::move(cmd));
        return true;
    }
    void abort() {
        aborted_ = true;
        while (!q_.empty()) q_.pop();
    }
    bool empty() const { return q_.empty(); }
    bool aborted() const { return aborted_; }
    int size() const { return static_cast<int>(q_.size()); }
};

// Safety controller: check sensor, abort if BLOCKED
void safetyCheck(float distanceM, MotionQueue& queue) {
    if (detectObstacle(distanceM) == ObstacleStatus::BLOCKED)
        queue.abort();
}
// ─────────────────────────────────────────────────────────────────────────

TEST(RobotSafetyStopIntegration, FreePathAllowsMotion) {
    MotionQueue mq;
    mq.enqueue({"move forward"});
    safetyCheck(2.0f, mq);  // distance 2 m → FREE
    EXPECT_FALSE(mq.aborted());
    EXPECT_EQ(mq.size(), 1);
}

TEST(RobotSafetyStopIntegration, BlockedObstacleAbortsQueue) {
    MotionQueue mq;
    mq.enqueue({"move forward"});
    mq.enqueue({"turn left"});
    safetyCheck(0.1f, mq);  // 10 cm → BLOCKED
    EXPECT_TRUE(mq.aborted());
    EXPECT_TRUE(mq.empty());
}

TEST(RobotSafetyStopIntegration, AbortedQueueRejectsNewCommands) {
    MotionQueue mq;
    safetyCheck(0.1f, mq);
    bool ok = mq.enqueue({"resume"});
    EXPECT_FALSE(ok);
}

TEST(RobotSafetyStopIntegration, WarningZoneDoesNotAbort) {
    MotionQueue mq;
    mq.enqueue({"slow down"});
    safetyCheck(0.5f, mq);  // 50 cm → WARNING but not BLOCKED
    EXPECT_FALSE(mq.aborted());
}
