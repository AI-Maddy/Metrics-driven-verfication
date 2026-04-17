#include <gtest/gtest.h>
#include "Decorator.h"

TEST(Decorator, PlainPassThrough) {
    PlainTextProcessor p;
    EXPECT_EQ(p.process("hello"), "hello");
}

TEST(Decorator, UpperCaseDecorator) {
    auto proc = std::make_unique<UpperCaseDecorator>(
                    std::make_unique<PlainTextProcessor>());
    EXPECT_EQ(proc->process("hello world"), "HELLO WORLD");
}

TEST(Decorator, TrimDecorator) {
    auto proc = std::make_unique<TrimDecorator>(
                    std::make_unique<PlainTextProcessor>());
    EXPECT_EQ(proc->process("  hi  "), "hi");
}

TEST(Decorator, StackedDecorators) {
    // Trim then UpperCase
    auto proc = std::make_unique<UpperCaseDecorator>(
                    std::make_unique<TrimDecorator>(
                        std::make_unique<PlainTextProcessor>()));
    EXPECT_EQ(proc->process("  hello  "), "HELLO");
}
