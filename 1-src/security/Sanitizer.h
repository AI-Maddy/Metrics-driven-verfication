#pragma once
#include <string>
#include <algorithm>
#include <cctype>

inline bool isValidName(const std::string& s) {
    if (s.empty() || s.size() > 32) return false;
    return std::all_of(s.begin(), s.end(), ::isalnum);
}
