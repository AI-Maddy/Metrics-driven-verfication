#include "ImagingPipeline.h"
#include <gtest/gtest.h>

TEST(ImagingPipeline, ParsesMetadata) {
    ImagingPipeline p;
    std::vector<uint8_t> buf = {0,10, 0,20, 'A','B',0};
    auto m = p.parseMeta(buf);
    EXPECT_EQ(m.width, 10);
}
