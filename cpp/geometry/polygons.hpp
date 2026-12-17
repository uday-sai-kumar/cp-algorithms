#pragma once

#include "points.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace cp {

inline std::int64_t polygon_twice_area(const std::vector<Point>& vertices) {
    std::int64_t area = 0;
    for (std::size_t i = 0; i < vertices.size(); ++i) {
        area += cross(vertices[i], vertices[(i + 1) % vertices.size()]);
    }
    return area;
}

inline std::vector<Point> convex_hull(std::vector<Point> points) {
    std::ranges::sort(points);
    points.erase(std::ranges::unique(points).begin(), points.end());
    if (points.size() < 2) return points;
    const auto chain = [](auto begin, auto end) {
        std::vector<Point> result;
        for (auto it = begin; it != end; ++it) {
            while (result.size() > 1 && turn(result[result.size() - 2], result.back(), *it) <= 0) {
                result.pop_back();
            }
            result.push_back(*it);
        }
        result.pop_back();  // The opposite chain starts with this endpoint.
        return result;
    };
    auto lower = chain(points.begin(), points.end());
    auto upper = chain(points.rbegin(), points.rend());
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

inline bool convex_contains(const std::vector<Point>& hull, Point p) {
    if (hull.empty()) return false;
    if (hull.size() == 1) return p == hull.front();
    if (hull.size() == 2) return on_segment(hull[0], hull[1], p);
    auto first = turn(hull[0], hull[1], p);
    auto last = turn(hull[0], hull.back(), p);
    if (first < 0 || last > 0) return false;
    if (first == 0) return on_segment(hull[0], hull[1], p);
    if (last == 0) return on_segment(hull[0], hull.back(), p);
    std::size_t left = 1, right = hull.size() - 1;
    while (right - left > 1) {
        auto mid = left + (right - left) / 2;
        if (turn(hull[0], hull[mid], p) >= 0) left = mid;
        else right = mid;
    }
    return turn(hull[left], hull[right], p) >= 0;
}

struct LatticeCount { std::int64_t interior, boundary; };

inline LatticeCount lattice_points(const std::vector<Point>& polygon) {
    if (polygon.size() < 3) throw std::invalid_argument("need a simple lattice polygon");
    std::int64_t boundary = 0;
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        auto edge = polygon[(i + 1) % polygon.size()] - polygon[i];
        boundary += std::gcd(edge.x, edge.y);
    }
    auto area = std::abs(polygon_twice_area(polygon));
    auto interior_twice = area - boundary + 2;
    return {interior_twice / 2, boundary};
}

}  // namespace cp
