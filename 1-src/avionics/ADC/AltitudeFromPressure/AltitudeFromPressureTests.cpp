#include "AltitudeFromPressure.h"
#include <gtest/gtest.h>

TEST(AltitudeFromPressure, SeaLevel) {
    EXPECT_NEAR(AltitudeFromPressure::compute(1013.25f), 0.0f, 1e-2);
}
