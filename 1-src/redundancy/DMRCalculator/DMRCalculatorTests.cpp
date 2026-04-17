#include "DMRCalculator.h"
#include <gtest/gtest.h>

TEST(DMRCalculator, NormalOperation) {
    DMRCalculator d;
    EXPECT_EQ(d.compute(5), 10);
}

TEST(DMRCalculator, DetectsDivergence) {
    class BadDMR : public DMRCalculator {
    public:
        int computeB(int x) const { return x * 3; } // force mismatch
    };

    BadDMR d;
    EXPECT_THROW(d.compute(5), std::runtime_error);
}
