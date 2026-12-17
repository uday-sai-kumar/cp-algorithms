#pragma once

#include <algorithm>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {

struct SpanningForest {
    long long total_weight = 0;
    std::vector<int> edge_ids;
    int components = 0;
};

namespace spanning_detail {

using Edge = std::tuple<int, int, long long>;

inline long long add_weight(long long current, long long weight) {
    if ((weight > 0 && current > std::numeric_limits<long long>::max() - weight)
            || (weight < 0 && current < std::numeric_limits<long long>::min() - weight)) {
        throw std::overflow_error("forest weight exceeds long long");
    }
    return current + weight;
}

inline std::vector<int> sorted_edges(const std::vector<Edge>& edges) {
    std::vector<int> order(edges.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) {
        return std::pair{std::get<2>(edges[a]), a} < std::pair{std::get<2>(edges[b]), b};
    });
    return order;
}

inline SpanningForest kruskal(int n, const std::vector<Edge>& edges,
                              const std::vector<int>& order, int excluded = -1) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    std::vector<int> parent(n), size(n, 1);
    std::iota(parent.begin(), parent.end(), 0);
    const auto find = [&](int vertex) {
        int root = parent.at(vertex);
        while (root != parent[root]) {
            parent[root] = parent[parent[root]];
            root = parent[root];
        }
        return parent[vertex] = root;
    };

    SpanningForest result;
    result.components = n;
    for (int id : order) {
        if (id == excluded) continue;
        auto [a, b, weight] = edges[id];
        a = find(a);
        b = find(b);
        if (a == b) continue;
        if (size[a] < size[b]) std::swap(a, b);
        result.total_weight = add_weight(result.total_weight, weight);
        result.edge_ids.push_back(id);
        --result.components;
        parent[b] = a;
        size[a] += size[b];
    }
    return result;
}

}  // namespace spanning_detail

// Edges are (vertex, vertex, weight). IDs are positions in the input.
inline SpanningForest kruskal_forest(
        int n, const std::vector<std::tuple<int, int, long long>>& edges) {
    return spanning_detail::kruskal(n, edges, spanning_detail::sorted_edges(edges));
}

inline SpanningForest prim_forest(
        int n, const std::vector<std::tuple<int, int, long long>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    std::vector<std::vector<std::pair<int, int>>> graph(n);
    for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
        auto [a, b, weight] = edges[id];
        graph.at(a).emplace_back(b, id);
        graph.at(b).emplace_back(a, id);
    }
    using Entry = std::tuple<long long, int, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> ready;
    std::vector<bool> seen(n);
    SpanningForest result;
    const auto visit = [&](int vertex) {
        seen[vertex] = true;
        for (auto [next, id] : graph[vertex]) {
            if (!seen[next]) ready.emplace(std::get<2>(edges[id]), id, next);
        }
    };
    for (int root = 0; root < n; ++root) {
        if (seen[root]) continue;
        ++result.components;
        visit(root);
        while (!ready.empty()) {
            auto [weight, id, next] = ready.top();
            ready.pop();
            if (seen[next]) continue;
            result.total_weight = spanning_detail::add_weight(result.total_weight, weight);
            result.edge_ids.push_back(id);
            visit(next);
        }
    }
    return result;
}

// A different set of edges may have the same optimal weight.
inline std::optional<long long> second_best_mst_weight(
        int n, const std::vector<std::tuple<int, int, long long>>& edges) {
    auto order = spanning_detail::sorted_edges(edges);
    auto first = spanning_detail::kruskal(n, edges, order);
    if (first.components != 1) return std::nullopt;
    std::optional<long long> best;
    for (int excluded : first.edge_ids) {
        auto alternate = spanning_detail::kruskal(n, edges, order, excluded);
        if (alternate.components == 1 && (!best || alternate.total_weight < *best)) {
            best = alternate.total_weight;
        }
    }
    return best;
}

}  // namespace cp
