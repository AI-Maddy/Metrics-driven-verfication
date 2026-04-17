#include "OptionalConfig.h"
#include <gtest/gtest.h>

TEST(OptionalConfig, MissingValuesHandled) {
    Config c = ConfigLoader::load(false, false);
    EXPECT_FALSE(c.brightness.has_value());
    EXPECT_FALSE(c.mode.has_value());
}

TEST(OptionalConfig, PresentValuesHandled) {
    Config c = ConfigLoader::load(true, true);
    EXPECT_TRUE(c.brightness.has_value());
    EXPECT_TRUE(c.mode.has_value());
}
