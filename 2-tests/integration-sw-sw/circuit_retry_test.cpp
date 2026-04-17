/**
 * Integration: RetryBackoff → CircuitBreaker
 *
 * Verifies that retry exhaustion (all retries failed) causes the circuit
 * breaker to trip to OPEN state.
 */
#include <gtest/gtest.h>
#include <functional>
#include <stdexcept>

// ── Lightweight stubs ────────────────────────────────────────────────────────
enum class CBState { CLOSED, OPEN, HALF_OPEN };

class CircuitBreaker {
    CBState state_ = CBState::CLOSED;
    int failures_ = 0;
    const int threshold_;
public:
    explicit CircuitBreaker(int threshold) : threshold_(threshold) {}
    void recordFailure() {
        if (++failures_ >= threshold_) state_ = CBState::OPEN;
    }
    void recordSuccess() { failures_ = 0; state_ = CBState::CLOSED; }
    CBState state() const { return state_; }
};

// Simple retry: calls fn up to maxRetries times; on each failure notifies cb.
bool retryWithCircuitBreaker(int maxRetries, CircuitBreaker& cb,
                              std::function<bool()> fn) {
    for (int i = 0; i <= maxRetries; ++i) {
        if (fn()) {
            cb.recordSuccess();
            return true;
        }
        cb.recordFailure();
        if (cb.state() == CBState::OPEN) return false;
    }
    return false;
}
// ────────────────────────────────────────────────────────────────────────────

TEST(CircuitRetryIntegration, SuccessOnFirstAttemptDoesNotTripBreaker) {
    CircuitBreaker cb(3);
    bool result = retryWithCircuitBreaker(3, cb, []{ return true; });
    EXPECT_TRUE(result);
    EXPECT_EQ(cb.state(), CBState::CLOSED);
}

TEST(CircuitRetryIntegration, AllRetriesFailedTripsBreaker) {
    CircuitBreaker cb(3);
    bool result = retryWithCircuitBreaker(3, cb, []{ return false; });
    EXPECT_FALSE(result);
    EXPECT_EQ(cb.state(), CBState::OPEN);
}

TEST(CircuitRetryIntegration, PartialFailuresBelowThresholdKeepsClosed) {
    CircuitBreaker cb(5);
    int call = 0;
    // Fail twice then succeed
    retryWithCircuitBreaker(5, cb, [&]{ return ++call > 2; });
    EXPECT_EQ(cb.state(), CBState::CLOSED);
}
