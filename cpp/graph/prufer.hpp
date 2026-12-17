#pragma once

#include <cstddef>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

inline std::vector<int> prufer_encode(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (n < 2 || edges.size() != static_cast<std::size_t>(n - 1)) {
        throw std::invalid_argument("expected a tree on at least two vertices");
    }
    std::vector<std::vector<int>> graph(n);
    for (auto [a, b] : edges) {
        graph.at(a).push_back(b);
        graph.at(b).push_back(a);
    }
    // The largest label remains until the end of leaf removal.
    std::vector<int> parent(n, -1), order{n - 1};
    parent[n - 1] = n - 1;
    for (std::size_t i = 0; i < order.size(); ++i) {
        for (int neighbor : graph[order[i]]) {
            if (parent[neighbor] == -1) {
                parent[neighbor] = order[i];
                order.push_back(neighbor);
            }
        }
    }
    if (order.size() != static_cast<std::size_t>(n)) {
        throw std::invalid_argument("tree must be connected");
    }
    std::priority_queue<int, std::vector<int>, std::greater<int>> leaves;
    std::vector<std::size_t> degree(n);
    for (int v = 0; v < n; ++v) {
        degree[v] = graph[v].size();
        if (degree[v] == 1) leaves.push(v);
    }
    std::vector<int> code;
    for (int i = 0; i < n - 2; ++i) {
        int leaf = leaves.top();
        leaves.pop();
        int neighbor = parent[leaf];
        code.push_back(neighbor);
        if (--degree[neighbor] == 1) leaves.push(neighbor);
    }
    return code;
}

inline std::vector<std::pair<int, int>> prufer_decode(const std::vector<int>& code) {
    if (code.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - 2)) {
        throw std::invalid_argument("code is too long");
    }
    int n = static_cast<int>(code.size()) + 2;
    std::vector<int> degree(n, 1);
    for (int v : code) ++degree.at(v);
    std::priority_queue<int, std::vector<int>, std::greater<int>> leaves;
    for (int v = 0; v < n; ++v) {
        if (degree[v] == 1) leaves.push(v);
    }
    std::vector<std::pair<int, int>> edges;
    for (int neighbor : code) {
        int leaf = leaves.top();
        leaves.pop();
        edges.emplace_back(leaf, neighbor);
        if (--degree[neighbor] == 1) leaves.push(neighbor);
    }
    int leaf = leaves.top();
    leaves.pop();
    edges.emplace_back(leaf, leaves.top());
    return edges;
}

}  // namespace cp
