#include "InputSanitizer.h"
#include <gtest/gtest.h>

TEST(InputSanitizer, RemovesDangerousCharacters) {
    std::string s = "run;rm -rf /|echo hi";
    auto out = InputSanitizer::sanitize(s);
    EXPECT_EQ(out, "runrm -rf /echo hi");
}
