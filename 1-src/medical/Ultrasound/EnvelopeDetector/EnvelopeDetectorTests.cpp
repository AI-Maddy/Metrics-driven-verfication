#include "EnvelopeDetector.h"
#include <gtest/gtest.h>

TEST(EnvelopeDetector, ComputesEnvelope) {
    std::vector<float> rf = {3,4};
    auto e = EnvelopeDetector::envelope(rf);
    EXPECT_NEAR(e[1], 5.0f, 1e-3);
}
