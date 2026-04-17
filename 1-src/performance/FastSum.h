#pragma once
#include <vector>

inline int fastSum(const std::vector<int>& v) {
    int sum = 0;
    for (int x : v) sum += x;
    return sum;
}
