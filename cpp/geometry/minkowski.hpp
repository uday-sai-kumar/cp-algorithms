#pragma once

#include "polygons.hpp"
#include <algorithm>
#include <tuple>
#include <vector>

namespace cp {

inline std::vector<Point> minkowski_sum(std::vector<Point> left, std::vector<Point> right) {
    if (left.empty() || right.empty()) return {};
    if (left.size() < 3 || right.size() < 3) {
        std::vector<Point> points;
        for (auto p : left) for (auto q : right) points.push_back(p + q);
        return convex_hull(std::move(points));
    }
    const auto y_then_x = [](Point p, Point q) { return std::tie(p.y, p.x) < std::tie(q.y, q.x); };
    std::rotate(left.begin(), std::min_element(left.begin(), left.end(), y_then_x), left.end());
    std::rotate(right.begin(), std::min_element(right.begin(), right.end(), y_then_x), right.end());
    const auto half = [](Point edge) { return edge.y < 0 || (edge.y == 0 && edge.x < 0); };
    const auto before = [&](Point a, Point b) {
        return half(a) == half(b) ? cross(a, b) > 0 : half(a) < half(b);
    };
    Point current = left.front() + right.front();
    std::vector<Point> result;
    std::size_t i = 0, j = 0;
    while (i < left.size() || j < right.size()) {
        result.push_back(current);
        Point a{0, 0}, b{0, 0};
        if (i < left.size()) a = left[(i + 1) % left.size()] - left[i];
        if (j < right.size()) b = right[(j + 1) % right.size()] - right[j];
        bool take_left = i < left.size() && (j == right.size() || !before(b, a));
        bool take_right = j < right.size() && (i == left.size() || !before(a, b));
        if (take_left) {
            current = current + a;
            ++i;
        }
        if (take_right) {
            current = current + b;
            ++j;
        }
    }
    return result;
}

}  // namespace cp
