#include "JitterMeasurement.h"
#include <gtest/gtest.h>

TEST(JitterMeasurement, TracksMinMax) {
    JitterMeasurement jm;
    jm.recordTimestamp(0);
    jm.recordTimestamp(10);
    jm.recordTimestamp(25);
    jm.recordTimestamp(40);

    EXPECT_EQ(jm.minJitter(), 10);
    EXPECT_EQ(jm.maxJitter(), 15);
}
