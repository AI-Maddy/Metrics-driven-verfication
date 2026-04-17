#include <gtest/gtest.h>
#include "Factory.h"

TEST(Factory, CreatesProductA) {
    auto p = Factory::create("A");
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->name(), "ProductA");
}

TEST(Factory, CreatesProductB) {
    auto p = Factory::create("B");
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->name(), "ProductB");
}

TEST(Factory, UnknownTypeThrows) {
    EXPECT_THROW(Factory::create("Z"), std::invalid_argument);
}

TEST(Factory, PolymorphicDispatch) {
    std::unique_ptr<Product> p = Factory::create("A");
    EXPECT_EQ(p->name(), "ProductA");
}
