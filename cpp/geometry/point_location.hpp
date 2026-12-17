#pragma once

#include "segment_sweep.hpp"
#include <algorithm>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace cp {

struct LocatedEdge { std::size_t id; bool on_edge; };

// Isolate vertex x-coordinates, then keep the fixed vertical order in each slab.
class SlabPointLocator {
public:
    explicit SlabPointLocator(std::span<const SweepSegment> edges)
        : edges_(segment_sweep_detail::normalized(edges)) {
        using namespace segment_sweep_detail;
        for (std::size_t id = 0; id < edges_.size(); ++id) {
            auto [a, b] = edges_[id];
            xs_.push_back(a.x);
            xs_.push_back(b.x);
            if (a.x == b.x) vertical_[a.x].push_back(id);
        }
        std::ranges::sort(xs_);
        xs_.erase(std::ranges::unique(xs_).begin(), xs_.end());
        for (auto& entry : vertical_) {
            std::ranges::sort(entry.second, [&](auto a, auto b) { return edges_[a].a.y < edges_[b].a.y; });
        }
        for (std::size_t i = 1; i < xs_.size(); ++i) {
            auto& slab = slabs_.emplace_back();
            for (std::size_t id = 0; id < edges_.size(); ++id) {
                if (edges_[id].a.x <= xs_[i - 1] && xs_[i] <= edges_[id].b.x) slab.push_back(id);
            }
            auto mid_twice = xs_[i - 1] + xs_[i];
            std::ranges::sort(slab, [&](auto a, auto b) {
                return less(at_x(edges_[a], mid_twice, 2), at_x(edges_[b], mid_twice, 2));
            });
        }
    }

    // Return an edge on the query or the highest nonvertical edge below it.
    std::optional<LocatedEdge> query(Point p) const {
        using namespace segment_sweep_detail;
        check_coordinate(p);
        if (xs_.empty() || p.x < xs_.front() || p.x > xs_.back()) return std::nullopt;
        auto column = vertical_.find(p.x);
        if (column != vertical_.end()) {
            const auto& ids = column->second;
            auto at = std::ranges::upper_bound(ids, p.y, {}, [&](auto id) { return edges_[id].a.y; });
            if (at != ids.begin() && p.y <= edges_[*std::prev(at)].b.y) return LocatedEdge{*std::prev(at), true};
        }
        auto it = std::ranges::lower_bound(xs_, p.x);
        auto index = static_cast<std::size_t>(it - xs_.begin());
        std::optional<LocatedEdge> answer;
        auto inspect = [&](const std::vector<std::size_t>& slab) {
            const auto height = [&](auto id) { return at_x(edges_[id], p.x); };
            Height target{p.y, 1};
            auto at = std::ranges::lower_bound(slab, target, less, height);
            if (at != slab.end() && !less(target, height(*at))) {
                answer = LocatedEdge{*at, true};
            } else if (at != slab.begin() && (!answer || (!answer->on_edge && less(height(answer->id), height(*std::prev(at)))))) {
                answer = LocatedEdge{*std::prev(at), false};
            }
        };
        if (index > 0) inspect(slabs_[index - 1]);
        if (*it == p.x && index < slabs_.size()) inspect(slabs_[index]);
        return answer;
    }

private:
    std::vector<SweepSegment> edges_;
    std::vector<std::int64_t> xs_;
    std::vector<std::vector<std::size_t>> slabs_;
    std::map<std::int64_t, std::vector<std::size_t>> vertical_;
};

}  // namespace cp
