#include "Sensor.h"
#include <gtest/gtest.h>

struct FakeSensor {
    int read() { return 123; }
};

TEST(TypeErasure, WrapsAnySensor) {
    Sensor s(FakeSensor{});
    EXPECT_EQ(s.read(), 123);
}
