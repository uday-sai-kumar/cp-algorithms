#pragma once

#include "points.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

namespace cp {

inline std::optional<std::int64_t> closest_pair_squared(std::vector<Point> points) {
    if (points.size() < 2) return std::nullopt;
    std::ranges::sort(points);
    std::vector<Point> scratch(points.size());
    const auto by_y = [](Point a, Point b) {
        return a.y != b.y ? a.y < b.y : a.x < b.x;
    };

    const auto search = [&](auto&& self, std::size_t left, std::size_t right) -> std::int64_t {
        auto best = std::numeric_limits<std::int64_t>::max();
        if (right - left <= 3) {
            for (auto i = left; i < right; ++i) for (auto j = left; j < i; ++j) {
                auto offset = points[i] - points[j];
                best = std::min(best, dot(offset, offset));
            }
            std::sort(points.begin() + left, points.begin() + right, by_y);
            return best;
        }
        auto middle = left + (right - left) / 2;
        auto split_x = points[middle].x;
        auto left_best = self(self, left, middle);
        auto right_best = self(self, middle, right);
        best = std::min(left_best, right_best);
        std::merge(points.begin() + left, points.begin() + middle,
                   points.begin() + middle, points.begin() + right,
                   scratch.begin() + left, by_y);
        std::copy(scratch.begin() + left, scratch.begin() + right, points.begin() + left);
        std::size_t strip_end = left;
        for (auto i = left; i < right; ++i) {
            auto dx = points[i].x - split_x;
            if (dx * dx >= best) continue;
            for (auto j = strip_end; j > left; --j) {
                const auto previous = scratch[j - 1];
                auto offset = points[i] - previous;
                if (offset.y * offset.y >= best) break;
                best = std::min(best, dot(offset, offset));
            }
            scratch[strip_end++] = points[i];
        }
        return best;
    };
    return search(search, 0, points.size());
}

}  // namespace cp
