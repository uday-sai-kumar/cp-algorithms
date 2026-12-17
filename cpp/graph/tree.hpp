#pragma once

#include <bit>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

namespace tree_lca_detail {

inline std::vector<std::vector<int>> tree_adjacency(
        int n, const std::vector<std::pair<int, int>>& edges, int root) {
    if (n <= 0 || root < 0 || root >= n
            || edges.size() != static_cast<std::size_t>(n - 1)) {
        throw std::invalid_argument("expected a nonempty rooted tree");
    }
    std::vector<std::vector<int>> graph(n);
    for (auto [a, b] : edges) {
        graph.at(a).push_back(b);
        graph.at(b).push_back(a);
    }
    return graph;
}

struct RootedParents {
    std::vector<int> parent, depth;
};

// docs:begin lifting-rooting-iterative
inline RootedParents rooted_parents_iterative(
        const std::vector<std::vector<int>>& graph, int root) {
    RootedParents result{std::vector<int>(graph.size()), std::vector<int>(graph.size(), -1)};
    auto& [parent, depth] = result;
    parent[root] = root;
    depth[root] = 0;
    std::vector<int> queue{root};
    for (std::size_t index = 0; index < queue.size(); ++index) {
        int vertex = queue[index];
        for (int next : graph[vertex]) {
            if (depth[next] != -1) continue;
            parent[next] = vertex;
            depth[next] = depth[vertex] + 1;
            queue.push_back(next);
        }
    }
    if (queue.size() != graph.size()) throw std::invalid_argument("tree must be connected");
    return result;
}
// docs:end lifting-rooting-iterative

// docs:begin lifting-rooting-recursive
inline RootedParents rooted_parents_recursive(
        const std::vector<std::vector<int>>& graph, int root) {
    RootedParents result{std::vector<int>(graph.size()), std::vector<int>(graph.size(), -1)};
    auto& [parent, depth] = result;
    std::size_t reached = 0;
    const auto visit = [&](const auto& self, int vertex, int up, int level) -> void {
        parent[vertex] = up;
        depth[vertex] = level;
        ++reached;
        for (int next : graph[vertex]) {
            if (depth[next] == -1) self(self, next, vertex, level + 1);
        }
    };
    visit(visit, root, root, 0);
    if (reached != graph.size()) throw std::invalid_argument("tree must be connected");
    return result;
}
// docs:end lifting-rooting-recursive

struct EulerTour {
    std::vector<std::size_t> first;
    std::vector<int> depth, vertices;
};

// docs:begin lca-euler-tour-iterative
inline EulerTour euler_tour_iterative(const std::vector<std::vector<int>>& graph, int root) {
    EulerTour result{std::vector<std::size_t>(graph.size()), std::vector<int>(graph.size(), -1),
                     {root}};
    auto& [first, depth, tour] = result;
    depth[root] = 0;
    std::size_t reached = 1;
    std::vector<std::pair<int, std::size_t>> frames{{root, 0}};
    while (!frames.empty()) {
        auto& [vertex, edge] = frames.back();
        if (edge == graph[vertex].size()) {
            frames.pop_back();
            if (!frames.empty()) tour.push_back(frames.back().first);
            continue;
        }
        int next = graph[vertex][edge++];
        if (depth[next] != -1) continue;
        ++reached;
        depth[next] = depth[vertex] + 1;
        first[next] = tour.size();
        tour.push_back(next);
        frames.emplace_back(next, 0);
    }
    if (reached != graph.size()) throw std::invalid_argument("tree must be connected");
    return result;
}
// docs:end lca-euler-tour-iterative

// docs:begin lca-euler-tour-recursive
inline EulerTour euler_tour_recursive(const std::vector<std::vector<int>>& graph, int root) {
    EulerTour result{std::vector<std::size_t>(graph.size()), std::vector<int>(graph.size(), -1),
                     {}};
    auto& [first, depth, tour] = result;
    std::size_t reached = 0;
    const auto visit = [&](const auto& self, int vertex, int level) -> void {
        depth[vertex] = level;
        first[vertex] = tour.size();
        tour.push_back(vertex);
        ++reached;
        for (int next : graph[vertex]) {
            if (depth[next] == -1) {
                self(self, next, level + 1);
                tour.push_back(vertex);
            }
        }
    };
    visit(visit, root, 0);
    if (reached != graph.size()) throw std::invalid_argument("tree must be connected");
    return result;
}
// docs:end lca-euler-tour-recursive

}  // namespace tree_lca_detail

class LowestCommonAncestor {
public:
    LowestCommonAncestor(int n, const std::vector<std::pair<int, int>>& edges,
                         int root = 0, bool recursive = false) {
        auto graph = tree_lca_detail::tree_adjacency(n, edges, root);
        auto rooted = recursive ? tree_lca_detail::rooted_parents_recursive(graph, root)
                                : tree_lca_detail::rooted_parents_iterative(graph, root);
        depth_ = std::move(rooted.depth);
        ancestors_.assign(std::bit_width(static_cast<unsigned>(n)), std::vector<int>(n));
        ancestors_.front() = std::move(rooted.parent);
        for (std::size_t level = 1; level < ancestors_.size(); ++level) {
            const auto& previous = ancestors_[level - 1];
            for (int vertex = 0; vertex < n; ++vertex) {
                ancestors_[level][vertex] = previous[previous[vertex]];
            }
        }
    }

    std::optional<int> kth_ancestor(int vertex, int steps) const {
        int depth = depth_.at(vertex);
        if (steps < 0) throw std::invalid_argument("negative ancestor distance");
        if (steps > depth) return std::nullopt;
        return lift(vertex, steps);
    }

    int lca(int a, int b) const {
        int depth_a = depth_.at(a);
        int depth_b = depth_.at(b);
        if (depth_a < depth_b) {
            std::swap(a, b);
            std::swap(depth_a, depth_b);
        }
        a = lift(a, depth_a - depth_b);
        if (a == b) return a;

        for (auto level = ancestors_.rbegin(); level != ancestors_.rend(); ++level) {
            if ((*level)[a] != (*level)[b]) {
                a = (*level)[a];
                b = (*level)[b];
            }
        }
        return ancestors_.front()[a];
    }

    int distance(int a, int b) const {
        int ancestor = lca(a, b);
        return (depth_[a] - depth_[ancestor]) + (depth_[b] - depth_[ancestor]);
    }

private:
    std::vector<int> depth_;
    std::vector<std::vector<int>> ancestors_;

    int lift(int vertex, int steps) const {
        for (std::size_t bit = 0; steps != 0; ++bit, steps >>= 1) {
            if (steps & 1) vertex = ancestors_[bit][vertex];
        }
        return vertex;
    }
};

// LCA is the shallowest vertex between first occurrences in the Euler tour.
class EulerTourLca {
public:
    EulerTourLca(int n, const std::vector<std::pair<int, int>>& edges,
                 int root = 0, bool recursive = false) {
        auto graph = tree_lca_detail::tree_adjacency(n, edges, root);
        auto [first, depth, tour] = recursive ? tree_lca_detail::euler_tour_recursive(graph, root)
                                              : tree_lca_detail::euler_tour_iterative(graph, root);
        first_ = std::move(first);
        depth_ = std::move(depth);
        const std::size_t length = tour.size();
        minimum_.push_back(std::move(tour));
        for (int level = 1; level < std::bit_width(length); ++level) {
            std::size_t half = std::size_t{1} << (level - 1);
            const auto& previous = minimum_.back();
            std::vector<int> row;
            row.reserve(length - 2 * half + 1);
            for (std::size_t i = 0; i + half < previous.size(); ++i) {
                row.push_back(shallower(previous[i], previous[i + half]));
            }
            minimum_.push_back(std::move(row));
        }
    }

    int lca(int a, int b) const {
        std::size_t left = first_.at(a), right = first_.at(b);
        if (left > right) std::swap(left, right);
        std::size_t level = std::bit_width(right - left + 1) - 1;
        std::size_t width = std::size_t{1} << level;
        return shallower(minimum_[level][left], minimum_[level][right + 1 - width]);
    }

private:
    std::vector<std::size_t> first_;
    std::vector<int> depth_;
    std::vector<std::vector<int>> minimum_;

    int shallower(int a, int b) const { return depth_[a] <= depth_[b] ? a : b; }
};

}  // namespace cp
