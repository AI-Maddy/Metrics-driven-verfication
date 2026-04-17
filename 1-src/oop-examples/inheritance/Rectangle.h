#pragma once
#include "Shape.h"
#include <stdexcept>

class Rectangle : public Shape {
    double w_, h_;
public:
    Rectangle(double w, double h) : w_(w), h_(h) {
        if (w <= 0 || h <= 0)
            throw std::invalid_argument("Invalid dimensions");
    }
    double area() const override { return w_ * h_; }
};
