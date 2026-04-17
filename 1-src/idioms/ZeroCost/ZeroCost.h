#pragma once

template<typename T>
constexpr T add(T a, T b) {
    return a + b; // zero-cost abstraction
}
