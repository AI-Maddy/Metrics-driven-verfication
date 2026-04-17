#include "CircuitBreaker.h"
#include <gtest/gtest.h>

TEST(CircuitBreaker, OpensAfterFailures) {
    CircuitBreaker cb(3);
    auto fail = [] { return false; };

    cb.call(fail);
    cb.call(fail);
    cb.call(fail);

    EXPECT_EQ(cb.state(), CBState::Open);
}

TEST(CircuitBreaker, ClosedOnSuccess) {
    CircuitBreaker cb(2);
    auto ok = [] { return true; };

    cb.call(ok);
    EXPECT_EQ(cb.state(), CBState::Closed);
}
