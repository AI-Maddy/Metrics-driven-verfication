#include "GPIO.h"
#include <gtest/gtest.h>

TEST(GPIO, MockGPIOWorks) {
    MockGPIO pin;
    pin.write(true);
    EXPECT_TRUE(pin.read());
}
