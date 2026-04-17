#include "ADCDriver.h"
#include <gtest/gtest.h>

TEST(ADCDriver, CallsISR) {
    ADCDriver d;
    int last = 0;
    d.registerISR([&](int v){ last = v; });
    d.simulateSample(42);
    EXPECT_EQ(last, 42);
}
