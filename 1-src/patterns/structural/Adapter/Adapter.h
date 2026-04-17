#pragma once
#include <string>

// Adapter pattern — wraps an incompatible interface to match the expected one.
// Teaches: interface bridging, legacy-code integration, LSP with adapters.

// Target interface expected by client code
class Logger {
public:
    virtual ~Logger() = default;
    virtual void log(const std::string& message) = 0;
};

// Adaptee: legacy logging system with incompatible interface
class LegacyLogger {
public:
    void writeEntry(const char* msg, int severity) {
        lastMsg_ = msg;
        lastSeverity_ = severity;
    }
    const std::string& lastMsg() const { return lastMsg_; }
    int lastSeverity() const { return lastSeverity_; }
private:
    std::string lastMsg_;
    int lastSeverity_ = 0;
};

// Adapter: bridges Logger → LegacyLogger
class LegacyLoggerAdapter : public Logger {
    LegacyLogger& legacy_;
    int severity_;
public:
    explicit LegacyLoggerAdapter(LegacyLogger& l, int severity = 1)
        : legacy_(l), severity_(severity) {}

    void log(const std::string& message) override {
        legacy_.writeEntry(message.c_str(), severity_);
    }
};
