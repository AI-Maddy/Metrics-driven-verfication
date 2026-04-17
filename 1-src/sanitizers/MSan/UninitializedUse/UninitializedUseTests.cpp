#include "UninitializedUse.h"
#include <gtest/gtest.h>

TEST(UninitializedUse, StaticAnalysisShouldWarn) {
    UninitializedUse u;
    SUCCEED(); // do not call u.dangerous()
}
