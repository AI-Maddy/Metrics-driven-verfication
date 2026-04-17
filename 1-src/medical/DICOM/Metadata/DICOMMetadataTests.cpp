#include "DICOMMetadata.h"
#include <gtest/gtest.h>

TEST(DICOMMetadata, ParsesFields) {
    std::vector<uint8_t> buf = {
        0x00, 0x64, // width = 100
        0x00, 0x80, // height = 128
        'J','o','h','n',0
    };
    auto m = DICOMMetadata::parse(buf);
    EXPECT_EQ(m.width, 100);
    EXPECT_EQ(m.height, 128);
    EXPECT_EQ(m.patientName, "John");
}
