#pragma once
#include <memory>
#include <string>

// Decorator pattern — wraps a component to add behaviour without subclassing.
// Teaches: transparent wrapping, stacking decorators, interface preservation.

class TextProcessor {
public:
    virtual ~TextProcessor() = default;
    virtual std::string process(const std::string& text) const = 0;
};

class PlainTextProcessor : public TextProcessor {
public:
    std::string process(const std::string& text) const override { return text; }
};

// Base decorator — delegates to wrapped component
class TextProcessorDecorator : public TextProcessor {
protected:
    std::unique_ptr<TextProcessor> inner_;
public:
    explicit TextProcessorDecorator(std::unique_ptr<TextProcessor> inner)
        : inner_(std::move(inner)) {}
};

// Concrete decorators
class UpperCaseDecorator : public TextProcessorDecorator {
public:
    using TextProcessorDecorator::TextProcessorDecorator;
    std::string process(const std::string& text) const override {
        std::string result = inner_->process(text);
        for (char& c : result) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return result;
    }
};

class TrimDecorator : public TextProcessorDecorator {
public:
    using TextProcessorDecorator::TextProcessorDecorator;
    std::string process(const std::string& text) const override {
        std::string result = inner_->process(text);
        auto start = result.find_first_not_of(" \t\n\r");
        auto end   = result.find_last_not_of(" \t\n\r");
        if (start == std::string::npos) return "";
        return result.substr(start, end - start + 1);
    }
};
