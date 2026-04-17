#include <gtest/gtest.h>
#include "Adapter.h"

TEST(Adapter, MessageForwardedToLegacy) {
    LegacyLogger legacy;
    LegacyLoggerAdapter adapter(legacy);
    adapter.log("hello");
    EXPECT_EQ(legacy.lastMsg(), "hello");
}

TEST(Adapter, SeverityForwarded) {
    LegacyLogger legacy;
    LegacyLoggerAdapter adapter(legacy, 3);
    adapter.log("error");
    EXPECT_EQ(legacy.lastSeverity(), 3);
}

TEST(Adapter, PolymorphicThroughTargetInterface) {
    LegacyLogger legacy;
    Logger* logger = new LegacyLoggerAdapter(legacy, 1);
    logger->log("poly");
    EXPECT_EQ(legacy.lastMsg(), "poly");
    delete logger;
}

TEST(Adapter, EmptyMessageHandled) {
    LegacyLogger legacy;
    LegacyLoggerAdapter adapter(legacy);
    adapter.log("");
    EXPECT_EQ(legacy.lastMsg(), "");
}
