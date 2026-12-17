#pragma once

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
namespace tree_structure_detail {

struct RootedTree {
    std::vector<std::vector<int>> graph;
    std::vector<int> parent;
    std::vector<int> depth;
    std::vector<int> order;
};

inline RootedTree root_tree(int n, const std::vector<std::pair<int, int>>& edges, int root) {
    if (n <= 0 || root < 0 || root >= n
            || edges.size() != static_cast<std::size_t>(n - 1)) {
        throw std::invalid_argument("expected a nonempty rooted tree");
    }
    RootedTree tree{std::vector<std::vector<int>>(n), std::vector<int>(n, -1),
                    std::vector<int>(n), {root}};
    auto& [graph, parent, depth, order] = tree;
    for (auto [a, b] : edges) {
        graph.at(a).push_back(b);
        graph.at(b).push_back(a);
    }
    parent[root] = root;
    for (std::size_t index = 0; index < order.size(); ++index) {
        int vertex = order[index];
        for (int next : graph[vertex]) {
            if (parent[next] != -1) continue;
            parent[next] = vertex;
            depth[next] = depth[vertex] + 1;
            order.push_back(next);
        }
    }
    if (order.size() != graph.size()) throw std::invalid_argument("tree must be connected");
    return tree;
}

// docs:begin tarjan-lca-walk-iterative
template<class Finish, class Join>
void tarjan_walk_iterative(const RootedTree& tree, int root, Finish finish, Join join) {
    std::vector<std::pair<int, std::size_t>> frames{{root, 0}};
    while (!frames.empty()) {
        auto& [vertex, position] = frames.back();
        const auto& row = tree.graph[vertex];
        if (position < row.size()) {
            int next = row[position++];
            if (next != tree.parent[vertex]) frames.emplace_back(next, 0);
            continue;
        }
        finish(vertex);
        if (vertex != root) join(tree.parent[vertex], vertex);
        frames.pop_back();
    }
}
// docs:end tarjan-lca-walk-iterative

// docs:begin tarjan-lca-walk-recursive
template<class Finish, class Join>
void tarjan_walk_recursive(const RootedTree& tree, int root, Finish finish, Join join) {
    const auto visit = [&](const auto& self, int vertex) -> void {
        for (int next : tree.graph[vertex]) {
            if (next == tree.parent[vertex]) continue;
            self(self, next);
            join(vertex, next);
        }
        finish(vertex);
    };
    visit(visit, root);
}
// docs:end tarjan-lca-walk-recursive

}  // namespace tree_structure_detail

inline std::vector<int> tarjan_offline_lca(
        int n, const std::vector<std::pair<int, int>>& edges,
        const std::vector<std::pair<int, int>>& queries, int root = 0,
        bool recursive = false) {
    auto tree = tree_structure_detail::root_tree(n, edges, root);
    std::vector<std::vector<std::pair<int, std::size_t>>> pending(n);
    for (std::size_t i = 0; i < queries.size(); ++i) {
        auto [a, b] = queries[i];
        pending.at(a).emplace_back(b, i);
        pending.at(b).emplace_back(a, i);
    }

    std::vector<int> leader(n), size(n, 1), ancestor(n);
    std::iota(leader.begin(), leader.end(), 0);
    std::iota(ancestor.begin(), ancestor.end(), 0);
    const auto find = [&](int vertex) {
        while (vertex != leader[vertex]) {
            leader[vertex] = leader[leader[vertex]];
            vertex = leader[vertex];
        }
        return vertex;
    };

    std::vector<bool> finished(n);
    std::vector<int> answer(queries.size());
    const auto finish = [&](int vertex) {
        finished[vertex] = true;
        for (auto [other, query] : pending[vertex]) {
            if (finished[other]) answer[query] = ancestor[find(other)];
        }
    };
    const auto join = [&](int up, int child) {
        int a = find(up), b = find(child);
        if (size[a] < size[b]) std::swap(a, b);
        leader[b] = a;
        size[a] += size[b];
        ancestor[a] = up;
    };
    if (recursive) tree_structure_detail::tarjan_walk_recursive(tree, root, finish, join);
    else tree_structure_detail::tarjan_walk_iterative(tree, root, finish, join);
    return answer;
}

namespace tree_structure_detail {

// docs:begin centroid-decomposition-iterative
template<class Split>
void centroid_walk_iterative(const RootedTree& tree, const std::vector<bool>& removed,
                             Split split) {
    std::vector<std::pair<int, int>> pending{{0, -1}};
    while (!pending.empty()) {
        auto [seed, previous] = pending.back();
        pending.pop_back();
        int center = split(seed, previous);
        for (int next : tree.graph[center]) {
            if (!removed[next]) pending.emplace_back(next, center);
        }
    }
}
// docs:end centroid-decomposition-iterative

// docs:begin centroid-decomposition-recursive
template<class Split>
void centroid_walk_recursive(const RootedTree& tree, const std::vector<bool>& removed,
                             Split split) {
    const auto divide = [&](const auto& self, int seed, int previous) -> void {
        int center = split(seed, previous);
        for (int next : tree.graph[center]) {
            if (!removed[next]) self(self, next, center);
        }
    };
    divide(divide, 0, -1);
}
// docs:end centroid-decomposition-recursive

}  // namespace tree_structure_detail

// Returns the parent of each original vertex in the centroid tree.
inline std::vector<int> centroid_decomposition(
        int n, const std::vector<std::pair<int, int>>& edges, bool recursive = false) {
    if (n == 0 && edges.empty()) return {};
    auto tree = tree_structure_detail::root_tree(n, edges, 0);
    std::vector<int> parent(n, -1), local_parent(n), size(n);
    std::vector<bool> removed(n);
    const auto split = [&](int seed, int previous) {
        std::vector<int> component{seed};
        local_parent[seed] = -1;
        for (std::size_t i = 0; i < component.size(); ++i) {
            int vertex = component[i];
            for (int next : tree.graph[vertex]) {
                if (removed[next] || next == local_parent[vertex]) continue;
                local_parent[next] = vertex;
                component.push_back(next);
            }
        }
        for (int vertex : component) size[vertex] = 1;
        for (auto it = component.rbegin(); it != component.rend(); ++it) {
            int up = local_parent[*it];
            if (up != -1) size[up] += size[*it];
        }
        int total = static_cast<int>(component.size());
        int center = seed;
        for (int vertex : component) {
            int largest = total - size[vertex];
            for (int next : tree.graph[vertex]) {
                if (!removed[next] && local_parent[next] == vertex) {
                    largest = std::max(largest, size[next]);
                }
            }
            if (largest <= total / 2) {
                center = vertex;
                break;
            }
        }
        removed[center] = true;
        parent[center] = previous;
        return center;
    };
    if (recursive) tree_structure_detail::centroid_walk_recursive(tree, removed, split);
    else tree_structure_detail::centroid_walk_iterative(tree, removed, split);
    return parent;
}

struct TreePathSegment {
    int left;                 // Inclusive base-array index.
    int right;                // Exclusive base-array index.
    bool reversed;
};

class HeavyLightDecomposition {
public:
    HeavyLightDecomposition(int n, const std::vector<std::pair<int, int>>& edges,
                            int root = 0, bool recursive = false) {
        auto tree = tree_structure_detail::root_tree(n, edges, root);
        size_.assign(n, 1);
        std::vector<int> heavy(n, -1);
        for (auto it = tree.order.rbegin(); it != tree.order.rend(); ++it) {
            int vertex = *it;
            if (vertex == root) continue;
            int up = tree.parent[vertex];
            size_[up] += size_[vertex];
            if (heavy[up] == -1 || size_[vertex] > size_[heavy[up]]) heavy[up] = vertex;
        }
        head_.resize(n);
        position_.resize(n);
        if (recursive) layout_recursive(tree, heavy, root);
        else layout_iterative(tree, heavy, root);
        parent_ = std::move(tree.parent);
        depth_ = std::move(tree.depth);
    }

    int position(int vertex) const { return position_.at(vertex); }
    int vertex_at(int index) const { return vertices_.at(index); }

    std::pair<int, int> subtree_range(int vertex) const {
        int begin = position(vertex);
        return {begin, begin + size_[vertex]};
    }

    // Segments partition the inclusive a-to-b path in traversal order.
    std::vector<TreePathSegment> path_segments(int a, int b) const {
        head_.at(a);
        head_.at(b);
        std::vector<TreePathSegment> left, right;
        while (head_[a] != head_[b]) {
            if (depth_[head_[a]] >= depth_[head_[b]]) {
                left.push_back({position_[head_[a]], position_[a] + 1, true});
                a = parent_[head_[a]];
            } else {
                right.push_back({position_[head_[b]], position_[b] + 1, false});
                b = parent_[head_[b]];
            }
        }
        if (depth_[a] >= depth_[b]) {
            left.push_back({position_[b], position_[a] + 1, true});
        } else {
            left.push_back({position_[a], position_[b] + 1, false});
        }
        for (auto it = right.rbegin(); it != right.rend(); ++it) left.push_back(*it);
        return left;
    }

private:
    // docs:begin heavy-light-layout-iterative
    void layout_iterative(const tree_structure_detail::RootedTree& tree,
                          const std::vector<int>& heavy, int root) {
        std::vector<int> pending{root};
        while (!pending.empty()) {
            int head = pending.back();
            pending.pop_back();
            for (int vertex = head; vertex != -1; vertex = heavy[vertex]) {
                head_[vertex] = head;
                position_[vertex] = static_cast<int>(vertices_.size());
                vertices_.push_back(vertex);
                for (int next : tree.graph[vertex]) {
                    if (next != tree.parent[vertex] && next != heavy[vertex]) {
                        pending.push_back(next);
                    }
                }
            }
        }
    }
    // docs:end heavy-light-layout-iterative

    // docs:begin heavy-light-layout-recursive
    void layout_recursive(const tree_structure_detail::RootedTree& tree,
                          const std::vector<int>& heavy, int root) {
        const auto visit = [&](const auto& self, int vertex, int head) -> void {
            head_[vertex] = head;
            position_[vertex] = static_cast<int>(vertices_.size());
            vertices_.push_back(vertex);
            if (heavy[vertex] != -1) self(self, heavy[vertex], head);
            const auto& row = tree.graph[vertex];
            for (auto it = row.rbegin(); it != row.rend(); ++it) {
                int next = *it;
                if (next != tree.parent[vertex] && next != heavy[vertex]) {
                    self(self, next, next);
                }
            }
        };
        visit(visit, root, root);
    }
    // docs:end heavy-light-layout-recursive

    std::vector<int> size_, head_, position_, vertices_, parent_, depth_;
};

}  // namespace cp
