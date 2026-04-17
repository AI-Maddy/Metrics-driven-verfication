/**
 * Integration: TMRVoter + SensorFaultInjector
 *
 * Verifies that fault injection into one TMR channel is detected by the voter
 * and the majority output is still correct.
 */
#include <gtest/gtest.h>
#include <optional>

// ── Lightweight stubs ─────────────────────────────────────────────────────
enum class VoteResult { OK, SINGLE_FAULT, DOUBLE_FAULT, NO_MAJORITY };

struct VoteOutput {
    int value;
    VoteResult result;
    int faultyChannel;  // -1 = none, 0/1/2 = channel index
};

VoteOutput tmrVote(int a, int b, int c) {
    if (a == b && b == c) return {a, VoteResult::OK, -1};
    if (a == b) return {a, VoteResult::SINGLE_FAULT, 2};
    if (a == c) return {a, VoteResult::SINGLE_FAULT, 1};
    if (b == c) return {b, VoteResult::SINGLE_FAULT, 0};
    return {0, VoteResult::NO_MAJORITY, -1};
}

// Simple fault injector: replaces the value of one channel with a fault value
class FaultInjector {
    int channel_;
    int faultValue_;
    bool active_ = false;
public:
    FaultInjector(int channel, int faultValue)
        : channel_(channel), faultValue_(faultValue) {}
    void activate() { active_ = true; }
    void deactivate() { active_ = false; }
    int inject(int channel, int normal) const {
        return (active_ && channel == channel_) ? faultValue_ : normal;
    }
};
// ─────────────────────────────────────────────────────────────────────────

TEST(TMRFaultIntegration, NoFaultAllChannelsAgree) {
    FaultInjector fi(0, 99);
    int a = fi.inject(0, 10), b = fi.inject(1, 10), c = fi.inject(2, 10);
    auto out = tmrVote(a, b, c);
    EXPECT_EQ(out.value, 10);
    EXPECT_EQ(out.result, VoteResult::OK);
}

TEST(TMRFaultIntegration, SingleFaultDetectedMajorityCorrect) {
    FaultInjector fi(0, 99);
    fi.activate();
    int a = fi.inject(0, 10), b = fi.inject(1, 10), c = fi.inject(2, 10);
    // a is injected to 99, b and c are 10
    auto out = tmrVote(a, b, c);
    EXPECT_EQ(out.value, 10);
    EXPECT_EQ(out.result, VoteResult::SINGLE_FAULT);
    EXPECT_EQ(out.faultyChannel, 0);
}

TEST(TMRFaultIntegration, DoubleFaultNoMajority) {
    FaultInjector fi1(0, 99), fi2(1, 88);
    fi1.activate(); fi2.activate();
    int a = fi1.inject(0, 10), b = fi2.inject(1, 10), c = 10;
    auto out = tmrVote(a, b, c);
    EXPECT_EQ(out.result, VoteResult::NO_MAJORITY);
}

TEST(TMRFaultIntegration, FaultClearedResumesNormal) {
    FaultInjector fi(2, 99);
    fi.activate();
    {
        int a = fi.inject(0, 10), b = fi.inject(1, 10), c = fi.inject(2, 10);
        EXPECT_EQ(tmrVote(a, b, c).result, VoteResult::SINGLE_FAULT);
    }
    fi.deactivate();
    {
        int a = fi.inject(0, 10), b = fi.inject(1, 10), c = fi.inject(2, 10);
        EXPECT_EQ(tmrVote(a, b, c).result, VoteResult::OK);
    }
}
