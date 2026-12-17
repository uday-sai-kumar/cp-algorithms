#pragma once

#include <algorithm>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// Hierholzer traversal, where each input pair describes one undirected edge.
inline std::optional<std::vector<int>> undirected_euler_trail(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    std::vector<std::vector<std::pair<int, std::size_t>>> graph(n);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        auto [a, b] = edges[id];
        graph.at(a).emplace_back(b, id);
        graph.at(b).emplace_back(a, id);
    }
    if (n == 0) return std::vector<int>{};

    int odd = 0;
    int start = 0;
    for (int vertex = 0; vertex < n; ++vertex) {
        if (odd == 0 && !graph[vertex].empty()) start = vertex;
        if (graph[vertex].size() % 2 == 1) {
            ++odd;
            start = vertex;
        }
    }
    if (odd != 0 && odd != 2) return std::nullopt;

    std::vector<bool> used(edges.size());
    std::vector<std::size_t> cursor(n);
    std::vector<int> stack{start};
    std::vector<int> trail;
    while (!stack.empty()) {
        int vertex = stack.back();
        auto& edge = cursor[vertex];
        const auto& row = graph[vertex];
        while (edge < row.size() && used[row[edge].second]) ++edge;
        if (edge == row.size()) {
            trail.push_back(vertex);
            stack.pop_back();
        } else {
            auto [next, id] = row[edge++];
            used[id] = true;
            stack.push_back(next);
        }
    }
    if (trail.size() - 1 != edges.size()) return std::nullopt;
    std::reverse(trail.begin(), trail.end());
    return trail;
}

}  // namespace cp
