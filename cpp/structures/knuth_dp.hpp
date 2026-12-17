#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {

// Optimize contiguously merging an interval with a fixed charge cost(left,right).
// The rightmost minimizing split must be monotone in both endpoints.
template<class Cost>
std::int64_t knuth_merge_cost(std::size_t size, Cost cost) {
    if (size <= 1) return 0;
    if (size == std::numeric_limits<std::size_t>::max()) throw std::length_error("size too large");
    const auto dimension = size + 1;
    std::vector dp(dimension, std::vector<std::int64_t>(dimension));
    std::vector split(dimension, std::vector<std::size_t>(dimension));
    for (std::size_t i = 0; i < size; ++i) split[i][i + 1] = i + 1;
    for (std::size_t length = 2; length <= size; ++length) {
        for (std::size_t left = 0; left <= size - length; ++left) {
            const auto right = left + length;
            const auto first = std::max(left + 1, split[left][right - 1]);
            const auto last = std::min(right - 1, split[left + 1][right]);
            if (first > last) throw std::logic_error("empty Knuth split interval");
            auto best = dp[left][first] + dp[first][right];
            auto chosen = first;
            for (std::size_t k = first + 1; k <= last; ++k) {
                const auto score = dp[left][k] + dp[k][right];
                if (score <= best) {
                    best = score;
                    chosen = k;
                }
            }
            dp[left][right] = best + cost(left, right);
            split[left][right] = chosen;
        }
    }
    return dp[0][size];
}

}  // namespace cp
