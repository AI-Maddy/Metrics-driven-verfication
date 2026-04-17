// NOTE: We DO NOT execute overflow() in tests.
// This file exists so static analyzers and ASAN can detect the issue.

#include "BufferOverflow.h"
#include <gtest/gtest.h>

TEST(BufferOverflow, StaticAnalysisShouldWarn) {
    BufferOverflow b;
    SUCCEED();
}
