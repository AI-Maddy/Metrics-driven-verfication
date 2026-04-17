#include "DanglingReference.h"
#include <gtest/gtest.h>

TEST(DanglingReference, StaticAnalysisShouldWarn) {
    DanglingReference d;
    const int& r = d.bad();
    SUCCEED(); // never dereference r
}
