#include "TelemetryObserver.h"
#include <gtest/gtest.h>

TEST(Observer, NotifiesAllSubscribers) {
    TelemetrySubject s;
    int a = 0, b = 0;

    s.subscribe([&](int v){ a = v; });
    s.subscribe([&](int v){ b = v; });

    s.publish(42);

    EXPECT_EQ(a, 42);
    EXPECT_EQ(b, 42);
}
