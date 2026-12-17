#pragma once

#include <algorithm>
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {

struct PalindromeRadii {
    std::vector<std::size_t> odd, even;
};

inline PalindromeRadii palindrome_radii(std::string_view text) {
    const auto n = text.size();
    PalindromeRadii result{std::vector<std::size_t>(n), std::vector<std::size_t>(n)};
    std::size_t left = 0, right = 0;
    for (std::size_t i = 0; i < n; ++i) {
        auto radius = i < right ? std::min(right - i, result.odd[left + (right - 1 - i)]) : 1;
        while (radius <= i && radius < n - i && text[i - radius] == text[i + radius]) {
            ++radius;
        }
        result.odd[i] = radius;
        if (i + radius > right) {
            left = i - (radius - 1);
            right = i + radius;
        }
    }

    left = right = 0;
    for (std::size_t i = 0; i < n; ++i) {
        auto radius = i < right ? std::min(right - i, result.even[left + (right - i)]) : 0;
        while (radius < i && radius < n - i && text[i - radius - 1] == text[i + radius]) {
            ++radius;
        }
        result.even[i] = radius;
        if (i + radius > right) {
            left = i - radius;
            right = i + radius;
        }
    }
    return result;
}

}  // namespace cp
