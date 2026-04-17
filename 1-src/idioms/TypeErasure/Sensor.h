#pragma once
#include <memory>

class Sensor {
    struct Concept {
        virtual ~Concept() = default;
        virtual int read() = 0;
    };

    template<typename T>
    struct Model : Concept {
        T impl_;
        Model(T impl) : impl_(impl) {}
        int read() override { return impl_.read(); }
    };

    std::unique_ptr<Concept> self_;

public:
    template<typename T>
    Sensor(T impl) : self_(std::make_unique<Model<T>>(impl)) {}

    int read() { return self_->read(); }
};
