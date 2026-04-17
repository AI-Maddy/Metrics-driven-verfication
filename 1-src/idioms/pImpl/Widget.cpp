#include "Widget.h"

class Widget::Impl {
public:
    std::string name_;
};

Widget::Widget() : impl_(std::make_unique<Impl>()) {}
Widget::~Widget() = default;

Widget::Widget(Widget&& other) noexcept = default;
Widget& Widget::operator=(Widget&& other) noexcept = default;

void Widget::setName(const std::string& name) {
    impl_->name_ = name;
}

std::string Widget::name() const {
    return impl_->name_;
}
