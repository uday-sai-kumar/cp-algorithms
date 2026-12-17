#pragma once

#include <algorithm>
#include <compare>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct Point {
    std::int64_t x, y;
    auto operator<=>(const Point&) const = default;
};

inline Point operator+(Point a, Point b) { return {a.x + b.x, a.y + b.y}; }
inline Point operator-(Point a, Point b) { return {a.x - b.x, a.y - b.y}; }
inline std::int64_t dot(Point a, Point b) { return a.x * b.x + a.y * b.y; }
inline std::int64_t cross(Point a, Point b) { return a.x * b.y - a.y * b.x; }
inline std::int64_t turn(Point a, Point b, Point c) { return cross(b - a, c - a); }

inline bool on_segment(Point a, Point b, Point p) {
    return turn(a, b, p) == 0
        && std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x)
        && std::min(a.y, b.y) <= p.y && p.y <= std::max(a.y, b.y);
}

inline bool segments_intersect(Point a, Point b, Point c, Point d) {
    auto abc = turn(a, b, c), abd = turn(a, b, d);
    auto cda = turn(c, d, a), cdb = turn(c, d, b);
    const auto opposite = [](auto x, auto y) {
        return (x < 0 && y > 0) || (x > 0 && y < 0);
    };
    return (opposite(abc, abd) && opposite(cda, cdb))
        || (abc == 0 && on_segment(a, b, c)) || (abd == 0 && on_segment(a, b, d))
        || (cda == 0 && on_segment(c, d, a)) || (cdb == 0 && on_segment(c, d, b));
}

struct Line {
    std::int64_t a, b, c;  // a*x + b*y + c = 0
    auto operator<=>(const Line&) const = default;
};

inline Line line_through(Point p, Point q) {
    if (p == q) throw std::invalid_argument("line needs two distinct points");
    auto a = q.y - p.y;
    auto b = p.x - q.x;
    auto c = cross(q, p);
    auto scale = std::gcd(std::gcd(a, b), c);
    if (a < 0 || (a == 0 && b < 0)) scale = -scale;
    return {a / scale, b / scale, c / scale};
}

inline std::optional<std::pair<long double, long double>> line_intersection(Line first, Line second) {
    auto determinant = first.a * second.b - first.b * second.a;
    if (determinant == 0) return std::nullopt;
    auto x = first.b * second.c - first.c * second.b;
    auto y = first.c * second.a - first.a * second.c;
    return std::pair{static_cast<long double>(x) / determinant,
                     static_cast<long double>(y) / determinant};
}

inline std::vector<std::pair<long double, long double>> segment_intersection(
        Point a, Point b, Point c, Point d) {
    if (!segments_intersect(a, b, c, d)) return {};
    const auto coordinates = [](Point p) {
        return std::pair{static_cast<long double>(p.x), static_cast<long double>(p.y)};
    };
    if (a == b) return {coordinates(a)};
    if (c == d) return {coordinates(c)};
    if (turn(a, b, c) == 0 && turn(a, b, d) == 0) {
        Point lo = std::max(std::min(a, b), std::min(c, d));
        Point hi = std::min(std::max(a, b), std::max(c, d));
        if (lo == hi) return {coordinates(lo)};
        return {coordinates(lo), coordinates(hi)};
    }
    auto unique = line_intersection(line_through(a, b), line_through(c, d));
    return {unique.value()};
}

}  // namespace cp
