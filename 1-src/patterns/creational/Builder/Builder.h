#pragma once
#include <string>
#include <stdexcept>

// Builder pattern — fluent API for constructing complex objects step by step.
// Teaches: mandatory vs optional fields, invariant enforcement at build time.

struct NetworkConfig {
    std::string host;
    int port = 0;
    int timeoutMs = 5000;
    bool useTLS = false;
};

class NetworkConfigBuilder {
    NetworkConfig cfg_;
    bool hostSet_ = false;
    bool portSet_ = false;
public:
    NetworkConfigBuilder& host(const std::string& h) {
        cfg_.host = h;
        hostSet_ = true;
        return *this;
    }
    NetworkConfigBuilder& port(int p) {
        if (p <= 0 || p > 65535)
            throw std::invalid_argument("Invalid port");
        cfg_.port = p;
        portSet_ = true;
        return *this;
    }
    NetworkConfigBuilder& timeoutMs(int ms) {
        cfg_.timeoutMs = ms;
        return *this;
    }
    NetworkConfigBuilder& useTLS(bool tls) {
        cfg_.useTLS = tls;
        return *this;
    }
    NetworkConfig build() const {
        if (!hostSet_) throw std::logic_error("host is required");
        if (!portSet_) throw std::logic_error("port is required");
        return cfg_;
    }
};
