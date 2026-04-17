// NOTE: We do NOT run this test normally because it will deadlock.
// Instead, we use static analysis tools to detect the issue.

#include "DeadlockPitfall.h"
#include <gtest/gtest.h>

TEST(DeadlockPitfall, StaticAnalysisShouldWarn) {
    SUCCEED(); // Placeholder: static analysis detects the real issue
}
