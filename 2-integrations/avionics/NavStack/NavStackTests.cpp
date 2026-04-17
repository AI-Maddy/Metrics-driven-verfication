#include "NavStack.h"
#include <gtest/gtest.h>

TEST(NavStack, MasksBadSensor) {
    NavStack n;
    float alt = n.computeAltitude(1000, 1000, 500); // bad sensor
    EXPECT_NEAR(alt, n.computeAltitude(1000,1000,1000), 1e-2);
}
