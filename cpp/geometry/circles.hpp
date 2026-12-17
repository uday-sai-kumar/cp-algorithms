#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

namespace cp {

struct CirclePoint {
    long double x;
    long double y;
};

struct Circle {
    CirclePoint center;
    long double radius;
};

namespace circle_detail {

inline void check(CirclePoint point) {
    if (!std::isfinite(point.x) || !std::isfinite(point.y)) {
        throw std::invalid_argument("circle geometry requires finite coordinates");
    }
}

inline void check(Circle circle, long double tolerance) {
    check(circle.center);
    if (!std::isfinite(circle.radius) || circle.radius < 0
            || !(tolerance >= 0 && tolerance < 1)) {
        throw std::invalid_argument("invalid radius or relative tolerance");
    }
}

inline long double distance(CirclePoint a, CirclePoint b) {
    return std::hypot(a.x - b.x, a.y - b.y);
}

inline bool close(long double a, long double b, long double epsilon) {
    return std::abs(a - b) <= epsilon * std::max(a, b);
}

inline Circle diameter(CirclePoint a, CirclePoint b) {
    CirclePoint center{std::midpoint(a.x, b.x), std::midpoint(a.y, b.y)};
    return {center, std::max(distance(center, a), distance(center, b))};
}

inline Circle circumcircle(CirclePoint a, CirclePoint b, CirclePoint c) {
    long double ux = b.x - a.x, uy = b.y - a.y;
    long double vx = c.x - a.x, vy = c.y - a.y;
    long double scale = std::max({std::abs(ux), std::abs(uy), std::abs(vx), std::abs(vy)});
    if (scale == 0) return {a, 0};
    ux /= scale;
    uy /= scale;
    vx /= scale;
    vy /= scale;
    long double determinant = 2 * (ux * vy - uy * vx);
    if (determinant == 0) {
        Circle answer = diameter(a, b);
        for (Circle candidate : {diameter(a, c), diameter(b, c)}) {
            if (candidate.radius > answer.radius) answer = candidate;
        }
        return answer;
    }
    long double u2 = ux * ux + uy * uy, v2 = vx * vx + vy * vy;
    CirclePoint center{a.x + scale * ((vy * u2 - uy * v2) / determinant),
                       a.y + scale * ((ux * v2 - vx * u2) / determinant)};
    return {center, std::max({distance(center, a), distance(center, b), distance(center, c)})};
}

inline bool contains(Circle circle, CirclePoint point, long double epsilon) {
    long double gap = distance(circle.center, point);
    return gap <= circle.radius || close(gap, circle.radius, epsilon);
}

}  // namespace circle_detail

// Intersect with the infinite line through a and b.
inline std::vector<CirclePoint> circle_line_intersection(
        Circle circle, CirclePoint a, CirclePoint b, long double epsilon = 1e-12L) {
    circle_detail::check(circle, epsilon);
    circle_detail::check(a);
    circle_detail::check(b);
    long double length = circle_detail::distance(a, b);
    if (length == 0 || !std::isfinite(length)) throw std::invalid_argument("invalid line");
    long double ux = (b.x - a.x) / length, uy = (b.y - a.y) / length;
    long double signed_gap = (circle.center.y - a.y) * ux - (circle.center.x - a.x) * uy;
    long double gap = std::abs(signed_gap);
    bool tangent = circle_detail::close(gap, circle.radius, epsilon);
    if (gap > circle.radius && !tangent) return {};
    CirclePoint foot{circle.center.x + signed_gap * uy, circle.center.y - signed_gap * ux};
    if (tangent) return {foot};
    long double ratio = gap / circle.radius;
    long double half_chord = circle.radius * std::sqrt((1 - ratio) * (1 + ratio));
    return {{foot.x - ux * half_chord, foot.y - uy * half_chord},
            {foot.x + ux * half_chord, foot.y + uy * half_chord}};
}

// nullopt denotes coincident positive-radius circles; an empty vector means disjoint.
inline std::optional<std::vector<CirclePoint>> circle_circle_intersection(
        Circle a, Circle b, long double epsilon = 1e-12L) {
    circle_detail::check(a, epsilon);
    circle_detail::check(b, epsilon);
    long double distance = circle_detail::distance(a.center, b.center);
    if (!std::isfinite(distance)) throw std::overflow_error("center distance overflow");
    if (distance == 0) {
        if (a.radius != b.radius) return std::vector<CirclePoint>{};
        if (a.radius == 0) return std::vector{a.center};
        return std::nullopt;
    }

    long double scale = std::max({distance, a.radius, b.radius});
    long double d = distance / scale, r = a.radius / scale, s = b.radius / scale;
    long double outer = r + s, difference = (a.radius - b.radius) / scale;
    long double inner = std::abs(difference);
    bool outer_touch = circle_detail::close(d, outer, epsilon);
    bool inner_touch = circle_detail::close(d, inner, epsilon);
    if ((d > outer && !outer_touch) || (d < inner && !inner_touch)) {
        return std::vector<CirclePoint>{};
    }
    if (a.radius == 0) return std::vector{a.center};
    if (b.radius == 0) return std::vector{b.center};

    long double ux = (b.center.x - a.center.x) / distance;
    long double uy = (b.center.y - a.center.y) / distance;
    long double along = (d + difference * outer / d) / 2;
    CirclePoint base{a.center.x + ux * (along * scale), a.center.y + uy * (along * scale)};
    if (outer_touch || inner_touch) return std::vector{base};
    long double height = scale * std::sqrt(std::max(0.0L, (r - along) * (r + along)));
    return std::vector<CirclePoint>{{base.x - uy * height, base.y + ux * height},
                                    {base.x + uy * height, base.y - ux * height}};
}

// docs:begin enclosing-circle-iterative
inline std::optional<Circle> minimum_enclosing_circle(
        std::vector<CirclePoint> points, std::uint64_t seed = 0,
        long double epsilon = 1e-12L) {
    circle_detail::check(Circle{{0, 0}, 0}, epsilon);
    for (CirclePoint point : points) circle_detail::check(point);
    if (points.empty()) return std::nullopt;
    std::mt19937_64 generator(seed);
    std::shuffle(points.begin(), points.end(), generator);
    Circle best{points.front(), 0};
    for (std::size_t i = 1; i < points.size(); ++i) {
        if (circle_detail::contains(best, points[i], epsilon)) continue;
        best = {points[i], 0};
        for (std::size_t j = 0; j < i; ++j) {
            if (circle_detail::contains(best, points[j], epsilon)) continue;
            best = circle_detail::diameter(points[i], points[j]);
            for (std::size_t k = 0; k < j; ++k) {
                if (!circle_detail::contains(best, points[k], epsilon)) {
                    best = circle_detail::circumcircle(points[i], points[j], points[k]);
                }
            }
        }
    }
    for (CirclePoint point : points) {
        best.radius = std::max(best.radius, circle_detail::distance(best.center, point));
    }
    return best;
}

// docs:end enclosing-circle-iterative

// docs:begin enclosing-circle-recursive
inline std::optional<Circle> minimum_enclosing_circle_recursive(
        std::vector<CirclePoint> points, std::uint64_t seed = 0,
        long double epsilon = 1e-12L) {
    circle_detail::check(Circle{{0, 0}, 0}, epsilon);
    for (const auto point : points) circle_detail::check(point);
    if (points.empty()) return std::nullopt;
    std::mt19937_64 generator(seed);
    std::shuffle(points.begin(), points.end(), generator);

    std::array<CirclePoint, 3> boundary{};
    auto cover = [&](auto&& self, std::size_t prefix, std::size_t fixed) -> std::optional<Circle> {
        if (fixed == 3) return circle_detail::circumcircle(boundary[0], boundary[1], boundary[2]);
        std::optional<Circle> best;
        if (fixed == 1) best = Circle{boundary[0], 0};
        else if (fixed == 2) best = circle_detail::diameter(boundary[0], boundary[1]);
        for (std::size_t i = 0; i < prefix; ++i) {
            if (best && circle_detail::contains(*best, points[i], epsilon)) continue;
            boundary[fixed] = points[i];
            best = self(self, i, fixed + 1);
        }
        return best;
    };
    auto best = *cover(cover, points.size(), 0);
    for (const auto point : points) {
        best.radius = std::max(best.radius, circle_detail::distance(best.center, point));
    }
    return best;
}
// docs:end enclosing-circle-recursive

}  // namespace cp
