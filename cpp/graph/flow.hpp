#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {

class Dinic {
public:
    explicit Dinic(int vertices) {
        if (vertices < 0) throw std::invalid_argument("negative vertex count");
        adjacency_.resize(vertices);
    }

    void add_edge(int from, int to, long long capacity) {
        check_vertex(from);
        check_vertex(to);
        if (capacity < 0) throw std::invalid_argument("negative capacity");
        std::size_t forward = arcs_.size();
        arcs_.push_back({to, capacity});
        arcs_.push_back({from, 0});
        adjacency_[from].push_back(forward);
        adjacency_[to].push_back(forward ^ 1);
    }

    // Mutates the residual network and returns the additional flow sent.
    long long max_flow(int source, int sink,
                       long long limit = std::numeric_limits<long long>::max()) {
        return run_flow(source, sink, limit, &Dinic::augment);
    }

    long long max_flow_recursive(int source, int sink,
                                 long long limit = std::numeric_limits<long long>::max()) {
        return run_flow(source, sink, limit, &Dinic::augment_recursive);
    }

    // The source side of a minimum cut after a completed maximum flow.
    std::vector<bool> min_cut_reachable(int source) const {
        check_vertex(source);
        auto level = levels(source);
        std::vector<bool> reachable;
        reachable.reserve(level.size());
        for (int distance : level) reachable.push_back(distance != -1);
        return reachable;
    }

    // Edge IDs are zero-based insertion positions in add_edge().
    long long flow_on_edge(std::size_t edge) const {
        if (edge >= arcs_.size() / 2) throw std::out_of_range("invalid edge ID");
        return arcs_[2 * edge + 1].remaining;
    }

private:
    struct Arc {
        int to;
        long long remaining;
    };

    std::vector<Arc> arcs_;
    std::vector<std::vector<std::size_t>> adjacency_;

    using Search = long long (Dinic::*)(int, int, long long,
                                       std::vector<int>&, std::vector<std::size_t>&);

    long long run_flow(int source, int sink, long long limit, Search search) {
        check_vertex(source);
        check_vertex(sink);
        if (source == sink || limit < 0) throw std::invalid_argument("invalid flow request");
        long long flow = 0;
        while (flow < limit) {
            auto level = levels(source);
            if (level[sink] == -1) break;
            std::vector<std::size_t> cursor(adjacency_.size());
            while (flow < limit) {
                long long amount = (this->*search)(source, sink, limit - flow, level, cursor);
                if (amount == 0) break;
                flow += amount;
            }
        }
        return flow;
    }

    void check_vertex(int vertex) const {
        if (vertex < 0 || static_cast<std::size_t>(vertex) >= adjacency_.size()) {
            throw std::out_of_range("vertex is outside the network");
        }
    }

    std::vector<int> levels(int source) const {
        std::vector<int> level(adjacency_.size(), -1);
        std::vector<int> queue{source};
        level[source] = 0;
        for (std::size_t index = 0; index < queue.size(); ++index) {
            int vertex = queue[index];
            for (std::size_t edge : adjacency_[vertex]) {
                auto [next, remaining] = arcs_[edge];
                if (remaining > 0 && level[next] == -1) {
                    level[next] = level[vertex] + 1;
                    queue.push_back(next);
                }
            }
        }
        return level;
    }

    // docs:begin dinic-level-path-iterative
    long long augment(int source, int sink, long long limit, std::vector<int>& level,
                      std::vector<std::size_t>& cursor) {
        std::vector<int> vertices{source};
        std::vector<std::size_t> path;
        std::vector<long long> bottleneck{limit};
        while (!vertices.empty()) {
            int vertex = vertices.back();
            if (vertex == sink) {
                long long amount = bottleneck.back();
                for (std::size_t edge : path) {
                    arcs_[edge].remaining -= amount;
                    arcs_[edge ^ 1].remaining += amount;
                }
                return amount;
            }

            auto& position = cursor[vertex];
            const auto& row = adjacency_[vertex];
            while (position < row.size()) {
                const auto& arc = arcs_[row[position]];
                if (arc.remaining > 0 && level[arc.to] == level[vertex] + 1) break;
                ++position;
            }
            if (position == row.size()) {
                level[vertex] = -1;
                vertices.pop_back();
                bottleneck.pop_back();
                if (!path.empty()) {
                    path.pop_back();
                    ++cursor[vertices.back()];
                }
            } else {
                std::size_t edge = row[position];
                path.push_back(edge);
                vertices.push_back(arcs_[edge].to);
                bottleneck.push_back(std::min(bottleneck.back(), arcs_[edge].remaining));
            }
        }
        return 0;
    }
    // docs:end dinic-level-path-iterative

    // docs:begin dinic-level-path-recursive
    long long augment_recursive(int vertex, int sink, long long limit,
                                std::vector<int>& level, std::vector<std::size_t>& cursor) {
        if (vertex == sink) return limit;
        auto& position = cursor[vertex];
        const auto& row = adjacency_[vertex];
        while (position < row.size()) {
            std::size_t edge = row[position];
            auto& arc = arcs_[edge];
            if (arc.remaining > 0 && level[arc.to] == level[vertex] + 1) {
                long long amount = augment_recursive(
                    arc.to, sink, std::min(limit, arc.remaining), level, cursor);
                if (amount > 0) {
                    arc.remaining -= amount;
                    arcs_[edge ^ 1].remaining += amount;
                    return amount;
                }
            }
            ++position;
        }
        level[vertex] = -1;
        return 0;
    }
    // docs:end dinic-level-path-recursive
};

// Edges are (from, to, lower, upper). Without terminals this is a circulation.
inline std::optional<std::vector<long long>> flow_with_demands(
        int n, const std::vector<std::tuple<int, int, long long, long long>>& edges,
        std::optional<std::pair<int, int>> terminals = std::nullopt) {
    if (n < 0 || n > std::numeric_limits<int>::max() - 2) {
        throw std::invalid_argument("invalid vertex count");
    }
    if (terminals) {
        auto [source, sink] = *terminals;
        if (source < 0 || sink < 0 || source >= n || sink >= n || source == sink) {
            throw std::invalid_argument("invalid terminals");
        }
    }
    Dinic network(n + 2);
    std::vector<long long> balance(n);
    long long lowers = 0;
    for (auto [a, b, lower, upper] : edges) {
        if (a < 0 || b < 0 || a >= n || b >= n) throw std::out_of_range("invalid endpoint");
        if (lower < 0 || lower > upper) throw std::invalid_argument("invalid bounds");
        if (lower > std::numeric_limits<long long>::max() - lowers) {
            throw std::overflow_error("sum of lower bounds exceeds long long");
        }
        lowers += lower;
        balance[a] -= lower;
        balance[b] += lower;
        network.add_edge(a, b, upper - lower);
    }
    if (terminals) {
        auto [source, sink] = *terminals;
        network.add_edge(sink, source, lowers);
    }
    const int super_source = n, super_sink = n + 1;
    long long required = 0;
    for (int vertex = 0; vertex < n; ++vertex) {
        if (balance[vertex] > 0) {
            required += balance[vertex];
            network.add_edge(super_source, vertex, balance[vertex]);
        } else if (balance[vertex] < 0) {
            network.add_edge(vertex, super_sink, -balance[vertex]);
        }
    }
    if (network.max_flow(super_source, super_sink, required) != required) return std::nullopt;
    std::vector<long long> values;
    values.reserve(edges.size());
    for (std::size_t edge = 0; edge < edges.size(); ++edge) {
        values.push_back(std::get<2>(edges[edge]) + network.flow_on_edge(edge));
    }
    return values;
}

}  // namespace cp
