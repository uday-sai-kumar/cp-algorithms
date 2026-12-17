#pragma once

#include "circles.hpp"
#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct DirectedBoundary { CirclePoint from, to; };

// The intersection of the bounding polygon with the left sides of all lines.
inline std::vector<CirclePoint> intersect_half_planes(
        std::vector<CirclePoint> bounds, const std::vector<DirectedBoundary>& lines) {
    for (auto point : bounds) circle_detail::check(point);
    for (auto [from, to] : lines) {
        circle_detail::check(from);
        circle_detail::check(to);
        auto dx = to.x - from.x, dy = to.y - from.y;
        if ((dx == 0 && dy == 0) || !std::isfinite(dx) || !std::isfinite(dy)) {
            throw std::invalid_argument("half-plane needs a finite nonzero direction");
        }
        if (bounds.empty()) continue;
        auto cross_side = [&](CirclePoint p) {
            auto side = dx * (p.y - from.y) - dy * (p.x - from.x);
            if (!std::isfinite(side)) throw std::overflow_error("cross product overflow");
            return side;
        };
        std::vector<CirclePoint> clipped;
        auto push = [&](CirclePoint p) {
            if (clipped.empty() || clipped.back().x != p.x || clipped.back().y != p.y) {
                clipped.push_back(p);
            }
        };
        for (std::size_t i = 0; i < bounds.size(); ++i) {
            auto a = bounds[i], b = bounds[(i + 1) % bounds.size()];
            auto side_a = cross_side(a), side_b = cross_side(b);
            if (side_a >= 0) push(a);
            if ((side_a < 0 && side_b > 0) || (side_a > 0 && side_b < 0)) {
                auto ratio = side_a / (side_a - side_b);
                push({std::lerp(a.x, b.x, ratio), std::lerp(a.y, b.y, ratio)});
            }
        }
        if (clipped.size() > 1 && clipped.front().x == clipped.back().x
                               && clipped.front().y == clipped.back().y) clipped.pop_back();
        bounds = std::move(clipped);
    }
    return bounds;
}

}  // namespace cp
