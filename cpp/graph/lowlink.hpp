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

// Input edge positions serve as IDs, so parallel edges remain distinct.
inline LowlinkResult bridges_and_cut_vertices(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    std::vector<std::vector<std::pair<int, int>>> graph(n);
    for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
        auto [a, b] = edges[id];
        graph.at(a).emplace_back(b, id);
        graph.at(b).emplace_back(a, id);
    }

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

// Orient each edge of a connected bridgeless graph to make it strongly connected.
inline std::optional<std::vector<std::pair<int, int>>> strong_orientation(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (!bridges_and_cut_vertices(n, edges).bridge_ids.empty()) return std::nullopt;
    if (n == 0) return std::vector<std::pair<int, int>>{};
    std::vector<std::vector<std::pair<int, std::size_t>>> graph(n);
    for (std::size_t id = 0; id < edges.size(); ++id) {
        auto [a, b] = edges[id];
        graph[a].emplace_back(b, id);
        graph[b].emplace_back(a, id);
    }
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

}  // namespace cp
