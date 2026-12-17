#pragma once

#include "flow.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <unordered_set>
#include <utility>
#include <vector>

namespace cp {

inline long long edge_connectivity(int n, const std::vector<std::pair<int, int>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    long long best = 0;
    for (const auto& [a, b] : edges) {
        if (a < 0 || b < 0 || a >= n || b >= n) throw std::invalid_argument("invalid endpoint");
        if ((a == 0) != (b == 0)) {
            if (best == std::numeric_limits<long long>::max()) {
                throw std::overflow_error("edge degree exceeds long long");
            }
            ++best;
        }
    }
    for (int sink = 1; sink < n && best != 0; ++sink) {
        Dinic network(n);
        for (const auto& [a, b] : edges) {
            if (a == b) continue;
            network.add_edge(a, b, 1);
            network.add_edge(b, a, 1);
        }
        best = network.max_flow(0, sink, best);
    }
    return best;
}

// Adjacent terminals are skipped. A complete graph has connectivity n-1.
inline int vertex_connectivity(int n, const std::vector<std::pair<int, int>>& edges) {
    if (n < 0 || n > std::numeric_limits<int>::max() / 2) {
        throw std::invalid_argument("vertex splitting exceeds the supported vertex count");
    }
    std::vector<std::unordered_set<int>> adjacent(n);
    for (const auto& [a, b] : edges) {
        if (a < 0 || b < 0 || a >= n || b >= n) throw std::invalid_argument("invalid endpoint");
        if (a != b) {
            adjacent[a].insert(b);
            adjacent[b].insert(a);
        }
    }
    auto best = std::max(0, n - 1);
    for (int s = 0; s < n && best != 0; ++s) {
        for (int t = s + 1; t < n && best != 0; ++t) {
            if (adjacent[s].contains(t)) continue;
            Dinic network(2 * n);
            for (int u = 0; u < n; ++u) {
                network.add_edge(2 * u, 2 * u + 1, 1);
                for (const auto v : adjacent[u]) network.add_edge(2 * u + 1, 2 * v, n);
            }
            best = static_cast<int>(network.max_flow(2 * s + 1, 2 * t, best));
        }
    }
    return best;
}
}  // namespace cp
