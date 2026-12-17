#pragma once

#include "points.hpp"
#include <algorithm>
#include <array>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

using IntegerTriangle = std::array<Point, 3>;

inline long double triangle_union_area(const std::vector<IntegerTriangle>& triangles) {
    std::vector<std::pair<Point, Point>> edges;
    std::vector<long double> cuts;
    for (const auto& triangle : triangles) {
        for (auto p : triangle) {
            if (p.x < -2000 || p.x > 2000 || p.y < -2000 || p.y > 2000) {
                throw std::invalid_argument("triangle coordinate exceeds 2000");
            }
        }
        if (turn(triangle[0], triangle[1], triangle[2]) == 0) continue;
        for (std::size_t i = 0; i < 3; ++i) {
            auto a = triangle[i], b = triangle[(i + 1) % 3];
            edges.emplace_back(std::min(a, b), std::max(a, b));
            cuts.push_back(a.x);
        }
    }
    for (std::size_t i = 0; i < edges.size(); ++i) for (std::size_t j = 0; j < i; ++j) {
        const auto& [a, b] = edges[i];
        const auto& [c, d] = edges[j];
        for (auto [x, y] : segment_intersection(a, b, c, d)) cuts.push_back(x);
    }
    std::ranges::sort(cuts);
    cuts.erase(std::ranges::unique(cuts).begin(), cuts.end());
    long double area = 0;
    for (std::size_t slice = 1; slice < cuts.size(); ++slice) {
        auto center = std::midpoint(cuts[slice - 1], cuts[slice]);
        std::vector<std::pair<long double, long double>> spans;
        for (std::size_t first = 0; first < edges.size(); first += 3) {
            std::array<long double, 3> hits{};
            std::size_t count = 0;
            for (std::size_t j = 0; j < 3; ++j) {
                auto [a, b] = edges[first + j];
                if (a.x < center && center < b.x) {
                    hits[count++] = a.y + (center - a.x) * (b.y - a.y) / (b.x - a.x);
                }
            }
            if (count == 2) spans.emplace_back(std::min(hits[0], hits[1]), std::max(hits[0], hits[1]));
        }
        std::ranges::sort(spans);
        long double extent = 0;
        if (!spans.empty()) {
            auto [left, right] = spans.front();
            for (auto [bottom, top] : spans) {
                if (bottom > right) {
                    extent += right - left;
                    left = bottom;
                }
                right = std::max(right, top);
            }
            extent += right - left;
        }
        area += extent * (cuts[slice] - cuts[slice - 1]);
    }
    return area;
}

}  // namespace cp
