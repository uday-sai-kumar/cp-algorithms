#pragma once

#include <cstddef>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

inline std::vector<int> bfs(const std::vector<std::vector<int>>& graph,
                            int source) {
    if (source < 0 || static_cast<std::size_t>(source) >= graph.size()) {
        throw std::out_of_range("source is outside the graph");
    }
    std::vector<int> distance(graph.size(), -1);
    std::queue<int> ready;
    distance[source] = 0;
    ready.push(source);
    while (!ready.empty()) {
        int vertex = ready.front();
        ready.pop();
        for (int next : graph[vertex]) {
            if (distance[next] != -1) continue;
            distance[next] = distance[vertex] + 1;
            ready.push(next);
        }
    }
    return distance;
}

inline std::vector<int> dfs_iterative(
        const std::vector<std::vector<int>>& graph, int source) {
    if (source < 0 || static_cast<std::size_t>(source) >= graph.size()) {
        throw std::out_of_range("source is outside the graph");
    }
    std::vector<bool> seen(graph.size());
    std::vector<int> order{source};
    std::vector<std::pair<int, std::size_t>> frames{{source, 0}};
    seen[source] = true;
    while (!frames.empty()) {
        auto& [vertex, edge] = frames.back();
        if (edge == graph[vertex].size()) {
            frames.pop_back();
            continue;
        }
        int next = graph[vertex][edge++];
        if (!seen[next]) {
            seen[next] = true;
            order.push_back(next);
            frames.emplace_back(next, 0);
        }
    }
    return order;
}

inline std::vector<int> dfs_recursive(
        const std::vector<std::vector<int>>& graph, int source) {
    if (source < 0 || static_cast<std::size_t>(source) >= graph.size()) {
        throw std::out_of_range("source is outside the graph");
    }
    std::vector<bool> seen(graph.size());
    std::vector<int> order;
    const auto visit = [&](const auto& self, int vertex) -> void {
        seen[vertex] = true;
        order.push_back(vertex);
        for (int next : graph[vertex]) {
            if (!seen[next]) self(self, next);
        }
    };
    visit(visit, source);
    return order;
}

// Each undirected edge is represented in both adjacency lists.
inline std::vector<std::vector<int>> connected_components(
        const std::vector<std::vector<int>>& graph) {
    std::vector<bool> seen(graph.size());
    std::vector<std::vector<int>> groups;
    for (int root = 0; root < static_cast<int>(graph.size()); ++root) {
        if (seen[root]) continue;
        auto& group = groups.emplace_back(1, root);
        seen[root] = true;
        for (std::size_t index = 0; index < group.size(); ++index) {
            for (int next : graph[group[index]]) {
                if (!seen[next]) {
                    seen[next] = true;
                    group.push_back(next);
                }
            }
        }
    }
    return groups;
}

// Color every component of an undirected graph, or return nullopt.
inline std::optional<std::vector<int>> bipartite_coloring(
        const std::vector<std::vector<int>>& graph) {
    std::vector<int> color(graph.size(), -1);
    std::queue<int> ready;
    for (int root = 0; root < static_cast<int>(graph.size()); ++root) {
        if (color[root] != -1) continue;
        color[root] = 0;
        ready.push(root);
        while (!ready.empty()) {
            int vertex = ready.front();
            ready.pop();
            for (int next : graph[vertex]) {
                if (color[next] == color[vertex]) return std::nullopt;
                if (color[next] == -1) {
                    color[next] = 1 - color[vertex];
                    ready.push(next);
                }
            }
        }
    }
    return color;
}

}  // namespace cp
