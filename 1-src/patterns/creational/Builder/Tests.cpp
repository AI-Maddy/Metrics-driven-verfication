#include <gtest/gtest.h>
#include "Builder.h"

TEST(Builder, FullySpecifiedConfig) {
    auto cfg = NetworkConfigBuilder{}
                   .host("localhost")
                   .port(8080)
                   .timeoutMs(1000)
                   .useTLS(true)
                   .build();
    EXPECT_EQ(cfg.host, "localhost");
    EXPECT_EQ(cfg.port, 8080);
    EXPECT_EQ(cfg.timeoutMs, 1000);
    EXPECT_TRUE(cfg.useTLS);
}

TEST(Builder, DefaultOptionalValues) {
    auto cfg = NetworkConfigBuilder{}.host("h").port(80).build();
    EXPECT_EQ(cfg.timeoutMs, 5000);
    EXPECT_FALSE(cfg.useTLS);
}

TEST(Builder, MissingHostThrows) {
    EXPECT_THROW(NetworkConfigBuilder{}.port(80).build(), std::logic_error);
}

TEST(Builder, MissingPortThrows) {
    EXPECT_THROW(NetworkConfigBuilder{}.host("h").build(), std::logic_error);
}

TEST(Builder, InvalidPortThrows) {
    EXPECT_THROW(NetworkConfigBuilder{}.host("h").port(0), std::invalid_argument);
    EXPECT_THROW(NetworkConfigBuilder{}.host("h").port(70000), std::invalid_argument);
}
