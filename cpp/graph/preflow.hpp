#pragma once

#include <algorithm>
#include <cstddef>
#include <deque>
#include <limits>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace cp {

using CapacityEdge = std::tuple<int, int, long long>;

namespace preflow_detail {
struct ResidualArc {
    int to;
    long long available;
};

struct ResidualNetwork {
    std::vector<std::vector<std::size_t>> outgoing;
    std::vector<ResidualArc> arcs;
    long long capacity_bound = 0;

    ResidualNetwork(int n, const std::vector<CapacityEdge>& edges, int source, int sink) {
        if (n <= 1 || source < 0 || sink < 0 || source >= n || sink >= n || source == sink) {
            throw std::invalid_argument("invalid flow vertices");
        }
        outgoing.resize(n);
        for (const auto& [from, to, capacity] : edges) {
            if (from < 0 || to < 0 || from >= n || to >= n || capacity < 0) {
                throw std::invalid_argument("invalid directed capacity edge");
            }
            if (from == to || capacity == 0) continue;
            if (capacity > std::numeric_limits<long long>::max() - capacity_bound) {
                throw std::overflow_error("sum of capacities exceeds long long");
            }
            capacity_bound += capacity;
            const auto index = arcs.size();
            arcs.push_back({to, capacity});
            arcs.push_back({from, 0});
            outgoing[from].push_back(index);
            outgoing[to].push_back(index ^ 1U);
        }
    }

    void push(std::size_t index, long long amount) {
        arcs[index].available -= amount;
        arcs[index ^ 1U].available += amount;
    }
};

inline long long push_relabel(int n, const std::vector<CapacityEdge>& edges,
                               int source, int sink, bool highest_label) {
    ResidualNetwork residual(n, edges, source, sink);
    const auto count = residual.outgoing.size();
    std::vector<std::size_t> height(count), cursor(count);
    std::vector<long long> excess(count);
    std::deque<int> fifo;
    std::vector<std::vector<int>> buckets;
    if (highest_label) buckets.resize(2 * count + 1);
    std::size_t highest = 0;
    std::size_t active = 0;

    auto activate = [&](int vertex) {
        if (vertex == source || vertex == sink) return;
        ++active;
        if (highest_label) {
            buckets[height[vertex]].push_back(vertex);
            highest = std::max(highest, height[vertex]);
        } else {
            fifo.push_back(vertex);
        }
    };

    auto push = [&](int from, std::size_t edge, long long amount) {
        const auto to = residual.arcs[edge].to;
        if (excess[to] == 0) activate(to);
        residual.push(edge, amount);
        excess[from] -= amount;
        excess[to] += amount;
    };

    height[source] = count;
    for (const auto edge : residual.outgoing[source]) {
        if (residual.arcs[edge].available > 0) push(source, edge, residual.arcs[edge].available);
    }

    while (active != 0) {
        int vertex;
        if (highest_label) {
            while (buckets[highest].empty()) --highest;
            vertex = buckets[highest].back();
            buckets[highest].pop_back();
        } else {
            vertex = fifo.front();
            fifo.pop_front();
        }
        --active;

        const auto& adjacent = residual.outgoing[vertex];
        while (excess[vertex] > 0) {
            auto& next = cursor[vertex];
            if (next == adjacent.size()) {
                auto lowest_neighbor = 2 * count;
                for (const auto edge : adjacent) {
                    const auto& arc = residual.arcs[edge];
                    if (arc.available > 0) lowest_neighbor = std::min(lowest_neighbor, height[arc.to]);
                }
                height[vertex] = lowest_neighbor + 1;
                next = 0;
            } else {
                const auto edge = adjacent[next];
                const auto& arc = residual.arcs[edge];
                if (arc.available > 0 && height[vertex] == height[arc.to] + 1) {
                    push(vertex, edge, std::min(excess[vertex], arc.available));
                } else {
                    ++next;
                }
            }
        }
    }
    return excess[sink];
}
}  // namespace preflow_detail

inline long long push_relabel_flow(int n, const std::vector<CapacityEdge>& edges,
                                   int source, int sink) {
    return preflow_detail::push_relabel(n, edges, source, sink, false);
}

inline long long highest_label_flow(int n, const std::vector<CapacityEdge>& edges,
                                     int source, int sink) {
    return preflow_detail::push_relabel(n, edges, source, sink, true);
}
}  // namespace cp
