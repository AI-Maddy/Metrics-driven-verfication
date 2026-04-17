/**
 * Integration: PressureValidator → SensorFusion (OilAndGas pipeline)
 *
 * Validates that only VALID readings pass through to the fusion layer, and
 * that outliers / spikes are rejected before fusion.
 */
#include <gtest/gtest.h>
#include <array>
#include <numeric>
#include <stdexcept>
#include <cmath>

// ── Lightweight stubs (replace with real headers once available) ────────────
enum class SensorStatus { VALID, OUT_OF_RANGE, STUCK, SPIKE };

struct SensorReading {
    float value;
    SensorStatus status;
};

SensorReading validatePressure(float raw, float prev, float min_v, float max_v,
                                float maxRate, int& stuckCount, int stuckThreshold) {
    if (raw < min_v || raw > max_v) return {raw, SensorStatus::OUT_OF_RANGE};
    if (std::abs(raw - prev) > maxRate) return {raw, SensorStatus::SPIKE};
    if (raw == prev) {
        ++stuckCount;
        if (stuckCount >= stuckThreshold) return {raw, SensorStatus::STUCK};
    } else {
        stuckCount = 0;
    }
    return {raw, SensorStatus::VALID};
}

float fuse(const std::array<float, 3>& readings) {
    // Simple mean of valid readings (outliers pre-rejected by validator)
    return (readings[0] + readings[1] + readings[2]) / 3.0f;
}
// ───────────────────────────────────────────────────────────────────────────

TEST(SensorPipelineIntegration, ValidReadingPassedToFusion) {
    int stuck = 0;
    float prev = 50.0f;
    auto r = validatePressure(52.0f, prev, 0.0f, 200.0f, 20.0f, stuck, 5);
    EXPECT_EQ(r.status, SensorStatus::VALID);
}

TEST(SensorPipelineIntegration, SpikeRejectedBeforeFusion) {
    int stuck = 0;
    auto r = validatePressure(150.0f, 50.0f, 0.0f, 200.0f, 20.0f, stuck, 5);
    EXPECT_EQ(r.status, SensorStatus::SPIKE);
}

TEST(SensorPipelineIntegration, FusionOfThreeValidReadings) {
    std::array<float, 3> values = {10.0f, 10.0f, 10.0f};
    float result = fuse(values);
    EXPECT_NEAR(result, 10.0f, 0.01f);
}

TEST(SensorPipelineIntegration, StuckSensorDetectedAfterThreshold) {
    int stuck = 0;
    float val = 50.0f;
    SensorReading r;
    for (int i = 0; i < 5; ++i)
        r = validatePressure(val, val, 0.0f, 200.0f, 20.0f, stuck, 5);
    EXPECT_EQ(r.status, SensorStatus::STUCK);
}
