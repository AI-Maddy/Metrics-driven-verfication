#include "ObstacleDetector.h"
#include <gtest/gtest.h>

TEST(ObstacleDetector, DetectsObstacle) {
    ObstacleDetector d(1.0f);
    EXPECT_TRUE(d.detect({2.0f, 0.5f, 3.0f}));
}

TEST(ObstacleDetector, NoObstacle) {
    ObstacleDetector d(1.0f);
    EXPECT_FALSE(d.detect({2.0f, 5.0f, 3.0f}));
}
