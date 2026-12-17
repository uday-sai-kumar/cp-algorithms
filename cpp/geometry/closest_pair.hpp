#pragma once

#include "points.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

namespace cp {
namespace closest_pair_detail {

inline bool by_y(Point a, Point b) {
    return a.y != b.y ? a.y < b.y : a.x < b.x;
}

inline std::int64_t base_case(std::vector<Point>& points, std::size_t left,
                              std::size_t right) {
    auto best = std::numeric_limits<std::int64_t>::max();
    for (auto i = left; i < right; ++i) {
        for (auto j = left; j < i; ++j) {
            const auto offset = points[i] - points[j];
            best = std::min(best, dot(offset, offset));
        }
    }
    std::sort(points.begin() + left, points.begin() + right, by_y);
    return best;
}

inline std::int64_t combine(std::vector<Point>& points, std::vector<Point>& scratch,
                            std::size_t left, std::size_t middle, std::size_t right,
                            std::int64_t split_x, std::int64_t best) {
    std::merge(points.begin() + left, points.begin() + middle,
               points.begin() + middle, points.begin() + right,
               scratch.begin() + left, by_y);
    std::copy(scratch.begin() + left, scratch.begin() + right, points.begin() + left);
    std::size_t strip_end = left;
    for (auto i = left; i < right; ++i) {
        const auto dx = points[i].x - split_x;
        if (dx * dx >= best) continue;
        for (auto j = strip_end; j > left; --j) {
            const auto offset = points[i] - scratch[j - 1];
            if (offset.y * offset.y >= best) break;
            best = std::min(best, dot(offset, offset));
        }
        scratch[strip_end++] = points[i];
    }
    return best;
}
}  // namespace closest_pair_detail

// docs:begin closest-pair-recursive
inline std::optional<std::int64_t> closest_pair_squared(std::vector<Point> points) {
    if (points.size() < 2) return std::nullopt;
    std::ranges::sort(points);
    std::vector<Point> scratch(points.size());
    const auto search = [&](auto&& self, std::size_t left, std::size_t right) -> std::int64_t {
        if (right - left <= 3) return closest_pair_detail::base_case(points, left, right);
        const auto middle = left + (right - left) / 2;
        const auto split_x = points[middle].x;
        const auto left_best = self(self, left, middle);
        const auto right_best = self(self, middle, right);
        return closest_pair_detail::combine(points, scratch, left, middle, right,
                                             split_x, std::min(left_best, right_best));
    };
    return search(search, 0, points.size());
}
// docs:end closest-pair-recursive

// docs:begin closest-pair-iterative
inline std::optional<std::int64_t> closest_pair_squared_iterative(std::vector<Point> points) {
    if (points.size() < 2) return std::nullopt;
    std::ranges::sort(points);
    std::vector<Point> scratch(points.size());
    enum class Stage { start, left_done, right_done };
    struct Frame {
        std::size_t left, right, middle = 0;
        std::int64_t split_x = 0, left_best = 0;
        Stage stage = Stage::start;
    };
    std::vector<Frame> stack{{0, points.size()}};
    std::int64_t finished = 0;
    while (!stack.empty()) {
        auto& frame = stack.back();
        if (frame.right - frame.left <= 3) {
            finished = closest_pair_detail::base_case(points, frame.left, frame.right);
            stack.pop_back();
        } else if (frame.stage == Stage::start) {
            frame.middle = frame.left + (frame.right - frame.left) / 2;
            frame.split_x = points[frame.middle].x;
            frame.stage = Stage::left_done;
            stack.push_back({frame.left, frame.middle});
        } else if (frame.stage == Stage::left_done) {
            frame.left_best = finished;
            frame.stage = Stage::right_done;
            stack.push_back({frame.middle, frame.right});
        } else {
            finished = closest_pair_detail::combine(points, scratch, frame.left, frame.middle,
                frame.right, frame.split_x, std::min(frame.left_best, finished));
            stack.pop_back();
        }
    }
    return finished;
}
// docs:end closest-pair-iterative

}  // namespace cp
