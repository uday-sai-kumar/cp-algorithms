#pragma once

#include <algorithm>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct LowlinkResult {
    std::vector<int> bridge_ids;
    std::vector<int> cut_vertices;
};

namespace lowlink_detail {

// Input edge positions serve as IDs, so parallel edges remain distinct.
inline std::vector<std::vector<std::pair<int, int>>> edge_adjacency(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    std::vector<std::vector<std::pair<int, int>>> graph(n);
    for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
        auto [a, b] = edges[id];
        graph.at(a).emplace_back(b, id);
        graph.at(b).emplace_back(a, id);
    }
    return graph;
}

}  // namespace lowlink_detail

// docs:begin lowlink-iterative
inline LowlinkResult bridges_and_cut_vertices(
        int n, const std::vector<std::pair<int, int>>& edges) {
    auto graph = lowlink_detail::edge_adjacency(n, edges);
    LowlinkResult result;
    std::vector<int> entered(n, -1), low(n), parent(n, -1);
    std::vector<int> parent_edge(n, -1), children(n);
    std::vector<std::size_t> cursor(n);
    std::vector<bool> cut(n);
    std::vector<int> stack;
    int timer = 0;
    for (int root = 0; root < n; ++root) {
        if (entered[root] != -1) continue;
        entered[root] = low[root] = timer++;
        stack.push_back(root);
        while (!stack.empty()) {
            int vertex = stack.back();
            if (cursor[vertex] < graph[vertex].size()) {
                auto [next, edge] = graph[vertex][cursor[vertex]++];
                if (edge == parent_edge[vertex]) continue;
                if (entered[next] != -1) {
                    low[vertex] = std::min(low[vertex], entered[next]);
                } else {
                    ++children[vertex];
                    parent[next] = vertex;
                    parent_edge[next] = edge;
                    entered[next] = low[next] = timer++;
                    stack.push_back(next);
                }
                continue;
            }

            stack.pop_back();
            int up = parent[vertex];
            if (up == -1) {
                cut[vertex] = children[vertex] > 1;
                continue;
            }
            if (low[vertex] > entered[up]) {
                result.bridge_ids.push_back(parent_edge[vertex]);
            }
            if (parent[up] != -1 && low[vertex] >= entered[up]) cut[up] = true;
            low[up] = std::min(low[up], low[vertex]);
        }
    }
    for (int vertex = 0; vertex < n; ++vertex) {
        if (cut[vertex]) result.cut_vertices.push_back(vertex);
    }
    return result;
}
// docs:end lowlink-iterative

// docs:begin lowlink-recursive
inline LowlinkResult bridges_and_cut_vertices_recursive(
        int n, const std::vector<std::pair<int, int>>& edges) {
    auto graph = lowlink_detail::edge_adjacency(n, edges);
    LowlinkResult result;
    std::vector<int> entered(n, -1);
    std::vector<bool> cut(n);
    int timer = 0;
    const auto visit = [&](const auto& self, int vertex, int parent_edge) -> int {
        int low = entered[vertex] = timer++;
        int children = 0;
        for (auto [next, edge] : graph[vertex]) {
            if (edge == parent_edge) continue;
            if (entered[next] != -1) {
                low = std::min(low, entered[next]);
                continue;
            }
            ++children;
            int child_low = self(self, next, edge);
            if (child_low > entered[vertex]) result.bridge_ids.push_back(edge);
            if (parent_edge != -1 && child_low >= entered[vertex]) cut[vertex] = true;
            low = std::min(low, child_low);
        }
        if (parent_edge == -1) cut[vertex] = children > 1;
        return low;
    };
    for (int root = 0; root < n; ++root) {
        if (entered[root] == -1) visit(visit, root, -1);
    }
    for (int vertex = 0; vertex < n; ++vertex) {
        if (cut[vertex]) result.cut_vertices.push_back(vertex);
    }
    return result;
}
// docs:end lowlink-recursive

// Orient each edge of a connected bridgeless graph to make it strongly connected.
// docs:begin strong-orientation-iterative
inline std::optional<std::vector<std::pair<int, int>>> strong_orientation(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (!bridges_and_cut_vertices(n, edges).bridge_ids.empty()) return std::nullopt;
    if (n == 0) return std::vector<std::pair<int, int>>{};
    auto graph = lowlink_detail::edge_adjacency(n, edges);
    std::vector<std::pair<int, int>> direction(edges.size());
    std::vector<bool> oriented(edges.size()), seen(n);
    std::vector<std::pair<int, std::size_t>> frames{{0, 0}};
    int reached = 1;
    seen[0] = true;
    while (!frames.empty()) {
        auto& [vertex, position] = frames.back();
        if (position == graph[vertex].size()) {
            frames.pop_back();
            continue;
        }
        auto [next, edge] = graph[vertex][position++];
        if (oriented[edge]) continue;
        oriented[edge] = true;
        direction[edge] = {vertex, next};
        if (!seen[next]) {
            seen[next] = true;
            ++reached;
            frames.emplace_back(next, 0);
        }
    }
    if (reached != n) return std::nullopt;
    return direction;
}
// docs:end strong-orientation-iterative

// docs:begin strong-orientation-recursive
inline std::optional<std::vector<std::pair<int, int>>> strong_orientation_recursive(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (!bridges_and_cut_vertices_recursive(n, edges).bridge_ids.empty()) return std::nullopt;
    if (n == 0) return std::vector<std::pair<int, int>>{};
    auto graph = lowlink_detail::edge_adjacency(n, edges);
    std::vector<std::pair<int, int>> direction(edges.size(), {-1, -1});
    std::vector<bool> seen(n);
    int reached = 0;
    const auto visit = [&](const auto& self, int vertex) -> void {
        seen[vertex] = true;
        ++reached;
        for (auto [next, edge] : graph[vertex]) {
            if (direction[edge].first != -1) continue;
            direction[edge] = {vertex, next};
            if (!seen[next]) self(self, next);
        }
    };
    visit(visit, 0);
    if (reached != n) return std::nullopt;
    return direction;
}
// docs:end strong-orientation-recursive

}  // namespace cp
