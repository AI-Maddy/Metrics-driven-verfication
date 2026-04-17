#include "SecureConfig.h"
#include <gtest/gtest.h>

TEST(SecureConfig, AcceptsValidConfig) {
    auto c = SecureConfigLoader::load(50, "AUTO");
    EXPECT_EQ(c.brightness, 50);
}

TEST(SecureConfig, RejectsInvalidBrightness) {
    EXPECT_THROW(SecureConfigLoader::load(-1, "AUTO"), std::runtime_error);
}

TEST(SecureConfig, RejectsInvalidMode) {
    EXPECT_THROW(SecureConfigLoader::load(50, "HACK"), std::runtime_error);
}
