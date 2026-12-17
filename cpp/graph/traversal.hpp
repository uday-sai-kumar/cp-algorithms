#pragma once

#include <cstddef>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// docs:begin bfs-iterative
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
// docs:end bfs-iterative

// docs:begin bfs-recursive
inline std::vector<int> bfs_recursive(const std::vector<std::vector<int>>& graph,
                                      int source) {
    if (source < 0 || static_cast<std::size_t>(source) >= graph.size()) {
        throw std::out_of_range("source is outside the graph");
    }
    std::vector<int> distance(graph.size(), -1);
    distance[source] = 0;
    const auto visit_layer = [&](const auto& self, const std::vector<int>& frontier,
                                 int depth) -> void {
        std::vector<int> next_frontier;
        for (int vertex : frontier) {
            for (int next : graph[vertex]) {
                if (distance[next] == -1) {
                    distance[next] = depth + 1;
                    next_frontier.push_back(next);
                }
            }
        }
        if (!next_frontier.empty()) self(self, next_frontier, depth + 1);
    };
    visit_layer(visit_layer, {source}, 0);
    return distance;
}
// docs:end bfs-recursive

// docs:begin dfs-iterative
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
// docs:end dfs-iterative

// docs:begin dfs-recursive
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
// docs:end dfs-recursive

// Each undirected edge is represented in both adjacency lists.
// docs:begin components-iterative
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
// docs:end components-iterative

// docs:begin components-recursive
inline std::vector<std::vector<int>> connected_components_recursive(
        const std::vector<std::vector<int>>& graph) {
    std::vector<bool> seen(graph.size());
    std::vector<std::vector<int>> groups;
    const auto visit = [&](const auto& self, int vertex, std::vector<int>& group) -> void {
        seen[vertex] = true;
        group.push_back(vertex);
        for (int next : graph[vertex]) {
            if (!seen[next]) self(self, next, group);
        }
    };
    for (int root = 0; root < static_cast<int>(graph.size()); ++root) {
        if (!seen[root]) visit(visit, root, groups.emplace_back());
    }
    return groups;
}
// docs:end components-recursive

// Color every component of an undirected graph, or return nullopt.
// docs:begin bipartite-coloring-iterative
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
// docs:end bipartite-coloring-iterative

// docs:begin bipartite-coloring-recursive
inline std::optional<std::vector<int>> bipartite_coloring_recursive(
        const std::vector<std::vector<int>>& graph) {
    std::vector<int> color(graph.size(), -1);
    const auto visit = [&](const auto& self, int vertex) -> bool {
        for (int next : graph[vertex]) {
            if (color[next] == color[vertex]) return false;
            if (color[next] == -1) {
                color[next] = 1 - color[vertex];
                if (!self(self, next)) return false;
            }
        }
        return true;
    };
    for (int root = 0; root < static_cast<int>(graph.size()); ++root) {
        if (color[root] == -1) {
            color[root] = 0;
            if (!visit(visit, root)) return std::nullopt;
        }
    }
    return color;
}
// docs:end bipartite-coloring-recursive

}  // namespace cp
