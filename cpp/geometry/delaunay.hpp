#pragma once

#include "circles.hpp"
#include "points.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

using DelaunayFace = std::array<std::size_t, 3>;

inline std::vector<DelaunayFace> delaunay_empty_circles(const std::vector<Point>& sites) {
    for (auto p : sites) {
        if (p.x < -5000 || p.x > 5000 || p.y < -5000 || p.y > 5000) {
            throw std::invalid_argument("Delaunay coordinate exceeds 5000");
        }
    }
    auto ordered = sites;
    std::ranges::sort(ordered);
    if (std::ranges::adjacent_find(ordered) != ordered.end()) throw std::invalid_argument("duplicate sites");
    const auto incircle = [](Point a, Point b, Point c, Point d) {
        auto u = a - d, v = b - d, w = c - d;
        return dot(u, u) * cross(v, w) + dot(v, v) * cross(w, u) + dot(w, w) * cross(u, v);
    };
    std::vector<DelaunayFace> faces;
    for (std::size_t a = 0; a < sites.size(); ++a)
        for (std::size_t b = a + 1; b < sites.size(); ++b)
            for (std::size_t c = b + 1; c < sites.size(); ++c) {
                auto winding = turn(sites[a], sites[b], sites[c]);
                if (winding == 0) continue;
                auto j = winding > 0 ? b : c;
                auto k = winding > 0 ? c : b;
                bool interior = false, tied = false;
                for (std::size_t d = 0; d < sites.size(); ++d) {
                    if (d == a || d == j || d == k) continue;
                    auto sign = incircle(sites[a], sites[j], sites[k], sites[d]);
                    if (sign > 0) {
                        interior = true;
                        break;
                    }
                    tied |= sign == 0;
                }
                if (interior) continue;
                if (tied) throw std::invalid_argument("four sites lie on an empty circumcircle");
                faces.push_back({a, j, k});
            }
    return faces;
}

struct VoronoiRay { CirclePoint origin, direction; };
struct VoronoiDual {
    std::vector<std::pair<CirclePoint, CirclePoint>> segments;
    std::vector<VoronoiRay> rays;
};

inline VoronoiDual voronoi_dual(const std::vector<Point>& sites) {
    auto faces = delaunay_empty_circles(sites);
    if (faces.empty()) throw std::invalid_argument("dual requires at least three noncollinear sites");
    struct Incident { Point edge; CirclePoint center; };
    std::map<std::pair<std::size_t, std::size_t>, Incident> seen;
    VoronoiDual result;
    auto real = [](Point p) { return CirclePoint{static_cast<long double>(p.x), static_cast<long double>(p.y)}; };
    for (auto [a, b, c] : faces) {
        auto center = circle_detail::circumcircle(real(sites[a]), real(sites[b]), real(sites[c])).center;
        for (auto [u, v] : {std::pair{a, b}, {b, c}, {c, a}}) {
            auto key = std::pair{std::min(u, v), std::max(u, v)};
            auto [it, first] = seen.try_emplace(key, Incident{sites[v] - sites[u], center});
            if (first) continue;
            result.segments.emplace_back(it->second.center, center);
            seen.erase(it);
        }
    }
    for (const auto& entry : seen) {
        auto [edge, center] = entry.second;
        result.rays.push_back({center, real(Point{edge.y, -edge.x})});
    }
    return result;
}

}  // namespace cp
