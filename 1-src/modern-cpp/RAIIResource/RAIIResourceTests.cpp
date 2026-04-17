#include "RAIIResource.h"
#include <gtest/gtest.h>

TEST(RAIIResource, MoveConstructorTransfersOwnership) {
    RAIIFile f1("test.txt", "w");
    RAIIFile f2(std::move(f1));
    EXPECT_NE(f2.get(), nullptr);
    EXPECT_EQ(f1.get(), nullptr);
}
