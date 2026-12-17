#pragma once

#include "points.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

inline std::vector<std::vector<std::size_t>> planar_face_walks(
        const std::vector<Point>& points,
        const std::vector<std::pair<std::size_t, std::size_t>>& edges) {
    if (points.empty()) return {};
    if (edges.empty()) return {{0}};
    std::vector<std::vector<std::size_t>> around(points.size());
    std::vector<std::size_t> destination;
    for (auto [a, b] : edges) {
        if (a >= points.size() || b >= points.size() || a == b || points[a] == points[b]) {
            throw std::invalid_argument("expected edges between distinct embedded vertices");
        }
        around[a].push_back(destination.size());
        destination.push_back(b);
        around[b].push_back(destination.size());
        destination.push_back(a);
    }
    std::vector<std::size_t> next(destination.size());
    const auto half = [](Point edge) { return edge.y < 0 || (edge.y == 0 && edge.x < 0); };
    for (std::size_t v = 0; v < points.size(); ++v) {
        auto& outgoing = around[v];
        std::ranges::sort(outgoing, [&](auto first, auto second) {
            auto a = points[destination[first]] - points[v];
            auto b = points[destination[second]] - points[v];
            return half(a) == half(b) ? cross(a, b) > 0 : half(a) < half(b);
        });
        for (std::size_t i = 0; i < outgoing.size(); ++i) {
            auto previous = i == 0 ? outgoing.size() - 1 : i - 1;
            next[outgoing[i] ^ 1] = outgoing[previous];
        }
    }
    std::vector<std::vector<std::size_t>> faces;
    std::vector<bool> used(destination.size());
    for (std::size_t start = 0; start < destination.size(); ++start) {
        if (used[start]) continue;
        std::vector<std::size_t> boundary;
        auto edge = start;
        do {
            used[edge] = true;
            boundary.push_back(destination[edge ^ 1]);
            edge = next[edge];
        } while (edge != start);
        faces.push_back(std::move(boundary));
    }
    return faces;
}

}  // namespace cp
