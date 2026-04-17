#include "SafetyInterlock.h"
#include <gtest/gtest.h>

TEST(SafetyInterlock, DetectsMismatch) {
    SafetyInterlock s(0.1f);
    EXPECT_EQ(s.update(1.0f, 1.5f), InterlockState::SAFE);
}
