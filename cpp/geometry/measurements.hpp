#pragma once

#include "points.hpp"
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

inline std::int64_t interval_union_length(std::vector<std::pair<std::int64_t, std::int64_t>> intervals) {
    for (auto [left, right] : intervals) {
        if (left > right) throw std::invalid_argument("interval left exceeds right");
    }
    if (intervals.empty()) return 0;
    std::ranges::sort(intervals);
    auto [left, right] = intervals.front();
    std::int64_t length = 0;
    for (std::size_t i = 1; i < intervals.size(); ++i) {
        auto [start, stop] = intervals[i];
        if (start > right) {
            length += right - left;
            left = start;
        }
        right = std::max(right, stop);
    }
    return length + (right - left);
}

inline std::int64_t manhattan_diameter(const std::vector<Point>& points) {
    if (points.empty()) return 0;
    auto min_sum = points[0].x + points[0].y, max_sum = min_sum;
    auto min_diff = points[0].x - points[0].y, max_diff = min_diff;
    for (auto p : points) {
        min_sum = std::min(min_sum, p.x + p.y);
        max_sum = std::max(max_sum, p.x + p.y);
        min_diff = std::min(min_diff, p.x - p.y);
        max_diff = std::max(max_diff, p.x - p.y);
    }
    return std::max(max_sum - min_sum, max_diff - min_diff);
}

// Sum floor((a*i + b)/m) for i in [0, n), using the Euclidean recurrence.
// docs:begin floor-sum-iterative
inline std::int64_t lattice_floor_sum(std::int64_t n, std::int64_t m,
                                     std::int64_t a, std::int64_t b) {
    if (n < 0 || m <= 0 || a < 0 || b < 0) throw std::invalid_argument("invalid floor-sum inputs");
    std::int64_t total = 0;
    while (n != 0) {
        total += (n * (n - 1) / 2) * (a / m) + n * (b / m);
        a %= m;
        b %= m;
        auto upper = a * n + b;
        if (upper < m) return total;
        n = upper / m;
        b = upper % m;
        std::swap(a, m);
    }
    return total;
}

// docs:end floor-sum-iterative

// docs:begin floor-sum-recursive
inline std::int64_t lattice_floor_sum_recursive(std::int64_t n, std::int64_t m,
                                               std::int64_t a, std::int64_t b) {
    if (n < 0 || m <= 0 || a < 0 || b < 0) throw std::invalid_argument("invalid floor-sum inputs");
    auto sum = [](auto&& self, std::int64_t count, std::int64_t divisor,
                  std::int64_t slope, std::int64_t intercept) -> std::int64_t {
        if (count == 0) return 0;
        const auto terms = (count * (count - 1) / 2) * (slope / divisor)
                          + count * (intercept / divisor);
        slope %= divisor;
        const auto upper = slope * count + intercept % divisor;
        if (upper < divisor) return terms;
        return terms + self(self, upper / divisor, slope, divisor, upper % divisor);
    };
    return sum(sum, n, m, a, b);
}
// docs:end floor-sum-recursive

}  // namespace cp
