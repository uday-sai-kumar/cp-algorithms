#pragma once

#include <algorithm>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

namespace euler_detail {

using Adjacency = std::vector<std::vector<std::pair<int, std::size_t>>>;

inline Adjacency edge_adjacency(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    Adjacency graph(n);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        auto [a, b] = edges[id];
        graph.at(a).emplace_back(b, id);
        graph.at(b).emplace_back(a, id);
    }
    return graph;
}

inline std::optional<int> start_vertex(const Adjacency& graph) {
    int odd = 0;
    int start = 0;
    for (int vertex = 0; vertex < static_cast<int>(graph.size()); ++vertex) {
        if (odd == 0 && !graph[vertex].empty()) start = vertex;
        if (graph[vertex].size() % 2 == 1) {
            ++odd;
            start = vertex;
        }
    }
    if (odd != 0 && odd != 2) return std::nullopt;
    return start;
}

}  // namespace euler_detail

// docs:begin hierholzer-iterative
inline std::optional<std::vector<int>> undirected_euler_trail(
        int n, const std::vector<std::pair<int, int>>& edges) {
    auto graph = euler_detail::edge_adjacency(n, edges);
    if (graph.empty()) return std::vector<int>{};
    auto start = euler_detail::start_vertex(graph);
    if (!start) return std::nullopt;

    std::vector<bool> used(edges.size());
    std::vector<std::size_t> cursor(n);
    std::vector<int> stack{*start};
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
// docs:end hierholzer-iterative

// docs:begin hierholzer-recursive
inline std::optional<std::vector<int>> undirected_euler_trail_recursive(
        int n, const std::vector<std::pair<int, int>>& edges) {
    auto graph = euler_detail::edge_adjacency(n, edges);
    if (graph.empty()) return std::vector<int>{};
    auto start = euler_detail::start_vertex(graph);
    if (!start) return std::nullopt;

    std::vector<bool> used(edges.size());
    std::vector<std::size_t> cursor(n);
    std::vector<int> trail;
    const auto visit = [&](const auto& self, int vertex) -> void {
        const auto& row = graph[vertex];
        auto& position = cursor[vertex];
        while (position < row.size()) {
            auto [next, edge] = row[position++];
            if (used[edge]) continue;
            used[edge] = true;
            self(self, next);
        }
        trail.push_back(vertex);
    };
    visit(visit, *start);
    if (trail.size() - 1 != edges.size()) return std::nullopt;
    std::reverse(trail.begin(), trail.end());
    return trail;
}
// docs:end hierholzer-recursive

}  // namespace cp
