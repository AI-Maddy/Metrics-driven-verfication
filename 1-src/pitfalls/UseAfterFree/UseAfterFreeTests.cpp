// NOTE: We DO NOT dereference the returned pointer.
// This test only ensures static analyzers can detect the issue.

#include "UseAfterFree.h"
#include <gtest/gtest.h>

TEST(UseAfterFree, StaticAnalysisShouldWarn) {
    UseAfterFree u;
    int* p = u.dangerous();
    EXPECT_NE(p, nullptr); // pointer exists but is invalid
}
