// ============================================================================
// MODULE: FilterStrategy.h
// PATTERN: Strategy
// DOMAIN: Medical Imaging, DAQ, Robotics, Automotive
// USE CASE:
//   - Select different filters at runtime (low-pass, high-pass, median).
// EXAMPLES:
//   - Medical: different reconstruction filters.
//   - DAQ: configurable signal filters.
//   - Robotics: sensor noise filters.
// ============================================================================

#pragma once
#include <vector>
#include <memory>

class IFilter {
public:
    virtual ~IFilter() = default;
    virtual void apply(std::vector<float>& data) = 0;
};

class LowPassFilter : public IFilter {
public:
    void apply(std::vector<float>& data) override {
        if (data.size() < 2) return;
        for (size_t i = 1; i < data.size(); ++i)
            data[i] = (data[i] + data[i-1]) / 2.0f;
    }
};

class HighPassFilter : public IFilter {
public:
    void apply(std::vector<float>& data) override {
        if (data.size() < 2) return;
        for (size_t i = data.size() - 1; i > 0; --i)
            data[i] = data[i] - data[i-1];
    }
};

class FilterContext {
    std::unique_ptr<IFilter> strategy_;

public:
    explicit FilterContext(std::unique_ptr<IFilter> s)
        : strategy_(std::move(s)) {}

    void setStrategy(std::unique_ptr<IFilter> s) {
        strategy_ = std::move(s);
    }

    void run(std::vector<float>& data) {
        if (strategy_) strategy_->apply(data);
    }
};
