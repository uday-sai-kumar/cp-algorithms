#pragma once

#include "points.hpp"
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct SweepSegment { Point a, b; };

namespace segment_sweep_detail {

inline void check_coordinate(Point p) {
    constexpr std::int64_t limit = 500000;
    if (p.x < -limit || p.x > limit || p.y < -limit || p.y > limit) {
        throw std::invalid_argument("coordinates exceed the exact sweep bound");
    }
}

inline std::vector<SweepSegment> normalized(std::span<const SweepSegment> segments) {
    std::vector<SweepSegment> normalized(segments.begin(), segments.end());
    for (auto& [a, b] : normalized) {
        check_coordinate(a);
        check_coordinate(b);
        if (b < a) std::swap(a, b);
    }
    return normalized;
}

struct Height { std::int64_t numerator, denominator; };

inline Height at_x(SweepSegment segment, std::int64_t x_num, std::int64_t x_den = 1) {
    auto [a, b] = segment;
    return {a.y * (b.x * x_den - x_num) + b.y * (x_num - a.x * x_den),
            (b.x - a.x) * x_den};
}

inline bool less(Height a, Height b) { return a.numerator * b.denominator < b.numerator * a.denominator; }

struct Order {
    using is_transparent = void;
    const std::vector<SweepSegment>& segments;
    const std::int64_t& x;
    bool operator()(std::size_t a, std::size_t b) const {
        auto left = at_x(segments[a], x), right = at_x(segments[b], x);
        if (less(left, right)) return true;
        if (less(right, left)) return false;
        return a < b;
    }
    bool operator()(std::size_t i, Height y) const { return less(at_x(segments[i], x), y); }
    bool operator()(Height y, std::size_t i) const { return less(y, at_x(segments[i], x)); }
};

struct Events { std::vector<std::size_t> starts, stops, vertical; };

}  // namespace segment_sweep_detail

inline std::optional<std::pair<std::size_t, std::size_t>>
find_intersecting_segments(std::span<const SweepSegment> input) {
    using namespace segment_sweep_detail;
    auto segments = normalized(input);
    std::map<std::int64_t, Events> events;
    for (std::size_t id = 0; id < segments.size(); ++id) {
        auto [a, b] = segments[id];
        if (a.x == b.x) events[a.x].vertical.push_back(id);
        else {
            events[a.x].starts.push_back(id);
            events[b.x].stops.push_back(id);
        }
    }
    std::int64_t x = 0;
    // Before the first intersection, the order of existing active edges cannot change.
    std::set<std::size_t, Order> active(Order{segments, x});
    auto meet = [&](std::size_t a, std::size_t b) {
        return segments_intersect(segments[a].a, segments[a].b, segments[b].a, segments[b].b);
    };
    for (auto& [event_x, event] : events) {
        x = event_x;
        for (auto id : event.starts) {
            auto next = active.lower_bound(id);
            if (next != active.end() && meet(id, *next)) return std::pair{id, *next};
            if (next != active.begin() && meet(id, *std::prev(next))) return std::pair{id, *std::prev(next)};
            active.insert(next, id);
        }
        std::ranges::sort(event.vertical, [&](auto a, auto b) { return segments[a].a.y < segments[b].a.y; });
        std::optional<std::size_t> previous;
        for (auto id : event.vertical) {
            auto [a, b] = segments[id];
            if (previous && segments[*previous].b.y >= a.y) return std::pair{*previous, id};
            previous = id;
            auto candidate = active.lower_bound(Height{a.y, 1});
            if (candidate != active.end() && !less(Height{b.y, 1}, at_x(segments[*candidate], x))) {
                return std::pair{id, *candidate};
            }
        }
        for (auto id : event.stops) {
            auto node = active.find(id);
            auto next = std::next(node);
            if (node != active.begin() && next != active.end() && meet(*std::prev(node), *next)) {
                return std::pair{*std::prev(node), *next};
            }
            active.erase(node);
        }
    }
    return std::nullopt;
}

}  // namespace cp
