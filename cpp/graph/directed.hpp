#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// docs:begin topological-order-iterative
inline std::optional<std::vector<int>> topological_order(
        const std::vector<std::vector<int>>& graph) {
    std::vector<std::size_t> indegree(graph.size());
    for (const auto& row : graph) {
        for (int next : row) ++indegree[next];
    }
    std::queue<int> ready;
    for (int vertex = 0; vertex < static_cast<int>(graph.size()); ++vertex) {
        if (indegree[vertex] == 0) ready.push(vertex);
    }

    std::vector<int> order;
    while (!ready.empty()) {
        int vertex = ready.front();
        ready.pop();
        order.push_back(vertex);
        for (int next : graph[vertex]) {
            if (--indegree[next] == 0) ready.push(next);
        }
    }
    if (order.size() != graph.size()) return std::nullopt;
    return order;
}
// docs:end topological-order-iterative

// docs:begin topological-order-recursive
inline std::optional<std::vector<int>> topological_order_recursive(
        const std::vector<std::vector<int>>& graph) {
    std::vector<int> state(graph.size());
    std::vector<int> order;
    const auto visit = [&](const auto& self, int vertex) -> bool {
        state[vertex] = 1;
        for (int next : graph[vertex]) {
            if (state[next] == 1) return false;
            if (state[next] == 0 && !self(self, next)) return false;
        }
        state[vertex] = 2;
        order.push_back(vertex);
        return true;
    };
    for (int root = 0; root < static_cast<int>(graph.size()); ++root) {
        if (state[root] == 0 && !visit(visit, root)) return std::nullopt;
    }
    std::reverse(order.begin(), order.end());
    return order;
}
// docs:end topological-order-recursive

namespace directed_detail {

inline std::vector<std::vector<int>> transpose(const std::vector<std::vector<int>>& graph) {
    std::vector<std::vector<int>> reversed(graph.size());
    for (int vertex = 0; vertex < static_cast<int>(graph.size()); ++vertex) {
        for (int next : graph[vertex]) reversed[next].push_back(vertex);
    }
    return reversed;
}

inline std::vector<int> restore_cycle(int vertex, int ancestor,
                                      const std::vector<int>& parent) {
    std::vector<int> cycle{vertex};
    while (cycle.back() != ancestor) cycle.push_back(parent[cycle.back()]);
    std::reverse(cycle.begin(), cycle.end());
    cycle.push_back(ancestor);
    return cycle;
}

}  // namespace directed_detail

// The components are listed in topological order of the condensation DAG.
// docs:begin kosaraju-iterative
inline std::vector<std::vector<int>> strongly_connected_components(
        const std::vector<std::vector<int>>& graph) {
    const int n = static_cast<int>(graph.size());
    auto transpose = directed_detail::transpose(graph);

    std::vector<bool> seen(n);
    std::vector<int> finish;
    std::vector<std::pair<int, std::size_t>> frames;
    for (int root = 0; root < n; ++root) {
        if (seen[root]) continue;
        seen[root] = true;
        frames.emplace_back(root, 0);
        while (!frames.empty()) {
            auto& [vertex, edge] = frames.back();
            if (edge == graph[vertex].size()) {
                finish.push_back(vertex);
                frames.pop_back();
                continue;
            }
            int next = graph[vertex][edge++];
            if (!seen[next]) {
                seen[next] = true;
                frames.emplace_back(next, 0);
            }
        }
    }

    std::vector<int> component(n, -1);
    std::vector<std::vector<int>> groups;
    for (auto it = finish.rbegin(); it != finish.rend(); ++it) {
        int root = *it;
        if (component[root] != -1) continue;
        int number = static_cast<int>(groups.size());
        auto& group = groups.emplace_back(1, root);
        component[root] = number;
        for (std::size_t index = 0; index < group.size(); ++index) {
            for (int next : transpose[group[index]]) {
                if (component[next] == -1) {
                    component[next] = number;
                    group.push_back(next);
                }
            }
        }
    }
    return groups;
}
// docs:end kosaraju-iterative

// docs:begin kosaraju-recursive
inline std::vector<std::vector<int>> strongly_connected_components_recursive(
        const std::vector<std::vector<int>>& graph) {
    auto transpose = directed_detail::transpose(graph);
    std::vector<bool> seen(graph.size());
    std::vector<int> finish;
    const auto visit = [&](const auto& self, int vertex) -> void {
        seen[vertex] = true;
        for (int next : graph[vertex]) {
            if (!seen[next]) self(self, next);
        }
        finish.push_back(vertex);
    };
    for (int root = 0; root < static_cast<int>(graph.size()); ++root) {
        if (!seen[root]) visit(visit, root);
    }

    std::fill(seen.begin(), seen.end(), false);
    std::vector<std::vector<int>> groups;
    const auto collect = [&](const auto& self, int vertex, std::vector<int>& group) -> void {
        seen[vertex] = true;
        group.push_back(vertex);
        for (int next : transpose[vertex]) {
            if (!seen[next]) self(self, next, group);
        }
    };
    for (auto it = finish.rbegin(); it != finish.rend(); ++it) {
        if (!seen[*it]) collect(collect, *it, groups.emplace_back());
    }
    return groups;
}
// docs:end kosaraju-recursive

// Return the vertices of a directed cycle, repeating the first at the end.
// docs:begin directed-cycle-iterative
inline std::optional<std::vector<int>> find_directed_cycle(
        const std::vector<std::vector<int>>& graph) {
    std::vector<int> state(graph.size()), parent(graph.size(), -1);
    std::vector<std::pair<int, std::size_t>> frames;
    for (int root = 0; root < static_cast<int>(graph.size()); ++root) {
        if (state[root] != 0) continue;
        state[root] = 1;
        frames.emplace_back(root, 0);
        while (!frames.empty()) {
            auto& [vertex, edge] = frames.back();
            if (edge == graph[vertex].size()) {
                state[vertex] = 2;
                frames.pop_back();
                continue;
            }
            int next = graph[vertex][edge++];
            if (state[next] == 0) {
                state[next] = 1;
                parent[next] = vertex;
                frames.emplace_back(next, 0);
            } else if (state[next] == 1) {
                return directed_detail::restore_cycle(vertex, next, parent);
            }
        }
    }
    return std::nullopt;
}
// docs:end directed-cycle-iterative

// docs:begin directed-cycle-recursive
inline std::optional<std::vector<int>> find_directed_cycle_recursive(
        const std::vector<std::vector<int>>& graph) {
    std::vector<int> state(graph.size()), parent(graph.size(), -1);
    const auto visit = [&](const auto& self, int vertex) -> std::optional<std::vector<int>> {
        state[vertex] = 1;
        for (int next : graph[vertex]) {
            if (state[next] == 1) return directed_detail::restore_cycle(vertex, next, parent);
            if (state[next] == 0) {
                parent[next] = vertex;
                if (auto cycle = self(self, next)) return cycle;
            }
        }
        state[vertex] = 2;
        return std::nullopt;
    };
    for (int root = 0; root < static_cast<int>(graph.size()); ++root) {
        if (state[root] == 0) {
            if (auto cycle = visit(visit, root)) return cycle;
        }
    }
    return std::nullopt;
}
// docs:end directed-cycle-recursive

class TwoSat {
public:
    explicit TwoSat(int variables) {
        if (variables < 0 || variables > std::numeric_limits<int>::max() / 2) {
            throw std::invalid_argument("variable count is out of range");
        }
        implication_.resize(2 * variables);
    }

    // (x_a == a_value) OR (x_b == b_value).
    void add_clause(int a, bool a_value, int b, bool b_value) {
        int lhs = literal(a, a_value);
        int rhs = literal(b, b_value);
        implication_[lhs ^ 1].push_back(rhs);
        implication_[rhs ^ 1].push_back(lhs);
    }

    std::optional<std::vector<bool>> solve() const {
        auto groups = strongly_connected_components(implication_);
        std::vector<int> component(implication_.size());
        for (int id = 0; id < static_cast<int>(groups.size()); ++id) {
            for (int vertex : groups[id]) component[vertex] = id;
        }
        std::vector<bool> assignment(implication_.size() / 2);
        for (std::size_t i = 0; i < assignment.size(); ++i) {
            int negative = component[2 * i];
            int positive = component[2 * i + 1];
            if (negative == positive) return std::nullopt;
            assignment[i] = positive > negative;
        }
        return assignment;
    }

private:
    std::vector<std::vector<int>> implication_;

    int literal(int variable, bool value) const {
        if (variable < 0
                || static_cast<std::size_t>(variable) >= implication_.size() / 2) {
            throw std::out_of_range("variable is outside the formula");
        }
        return 2 * variable + value;
    }
};

}  // namespace cp
