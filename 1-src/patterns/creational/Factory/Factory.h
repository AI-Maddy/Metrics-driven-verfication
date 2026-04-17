#pragma once
#include <memory>
#include <stdexcept>
#include <string>

// Factory Method pattern
// Creates Product objects without coupling to concrete types.

struct Product {
    virtual ~Product() = default;
    virtual std::string name() const = 0;
};

struct ConcreteProductA : Product {
    std::string name() const override { return "ProductA"; }
};

struct ConcreteProductB : Product {
    std::string name() const override { return "ProductB"; }
};

class Factory {
public:
    static std::unique_ptr<Product> create(const std::string& type) {
        if (type == "A") return std::make_unique<ConcreteProductA>();
        if (type == "B") return std::make_unique<ConcreteProductB>();
        throw std::invalid_argument("Unknown product type: " + type);
    }
};
