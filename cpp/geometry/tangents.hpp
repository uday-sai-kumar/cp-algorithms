#pragma once

#include "circles.hpp"
#include <algorithm>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <vector>

namespace cp {

struct TangentLine {
    long double a, b, c;  // Unit normal, a*x + b*y + c = 0.
};

inline std::optional<std::vector<TangentLine>> common_tangents(
        Circle first, Circle second, long double epsilon = 1e-12L) {
    circle_detail::check(first, epsilon);
    circle_detail::check(second, epsilon);
    if (first.radius == 0 || second.radius == 0) throw std::invalid_argument("positive radii required");
    auto distance = circle_detail::distance(first.center, second.center);
    if (!std::isfinite(distance)) throw std::overflow_error("center distance overflow");
    if (distance == 0) {
        if (first.radius == second.radius) return std::nullopt;
        return std::vector<TangentLine>{};
    }
    auto ux = (second.center.x - first.center.x) / distance;
    auto uy = (second.center.y - first.center.y) / distance;
    std::vector<TangentLine> lines;
    for (int side : {1, -1}) {
        auto offset = side * second.radius - first.radius;
        if (!std::isfinite(offset)) throw std::overflow_error("radius sum overflow");
        bool touching = circle_detail::close(distance, std::abs(offset), epsilon);
        if (std::abs(offset) > distance && !touching) continue;
        auto projection = touching ? std::copysign(1.0L, offset) : std::clamp(offset / distance, -1.0L, 1.0L);
        auto height = std::sqrt((1 - projection) * (1 + projection));
        for (int mirror : {1, -1}) {
            auto a = ux * projection - mirror * uy * height;
            auto b = uy * projection + mirror * ux * height;
            lines.push_back({a, b, first.radius - a * first.center.x - b * first.center.y});
            if (touching) break;
        }
    }
    return lines;
}

}  // namespace cp
