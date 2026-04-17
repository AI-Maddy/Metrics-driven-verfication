#pragma once
#include <vector>
#include <numeric>
#include <execution>
// V&V Example: parallel sum using std::execution::par
// Teaches: speedup factor, CPU utilisation, cache miss rate

inline int parallelSum(const std::vector<int>& v) {
    return std::reduce(std::execution::par, v.begin(), v.end());
}
