#pragma once

#include <algorithm>
#include <cstddef>
#include <deque>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {

using WeightedGraph = std::vector<std::vector<std::pair<int, long long>>>;
using WeightedEdge = std::tuple<int, int, long long>;

namespace shortest_path_detail {

inline long long add(long long a, long long b) {
    using Limits = std::numeric_limits<long long>;
    if ((b > 0 && a > Limits::max() - b) || (b < 0 && a < Limits::min() - b)) {
        throw std::overflow_error("path weight exceeds long long");
    }
    return a + b;
}

inline void check_source(std::size_t n, int source) {
    if (source < 0 || static_cast<std::size_t>(source) >= n) {
        throw std::out_of_range("source is outside the graph");
    }
}

}  // namespace shortest_path_detail

inline std::vector<std::optional<long long>> dijkstra(
        const WeightedGraph& graph, int source) {
    shortest_path_detail::check_source(graph.size(), source);
    using Entry = std::pair<long long, int>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> ready;
    std::vector<std::optional<long long>> distance(graph.size());
    distance[source] = 0;
    ready.emplace(0, source);
    while (!ready.empty()) {
        auto [current, vertex] = ready.top();
        ready.pop();
        if (current != distance[vertex]) continue;
        for (auto [next, weight] : graph[vertex]) {
            if (weight < 0) throw std::invalid_argument("Dijkstra requires nonnegative weights");
            long long candidate = shortest_path_detail::add(current, weight);
            if (!distance[next] || candidate < *distance[next]) {
                distance[next] = candidate;
                ready.emplace(candidate, next);
            }
        }
    }
    return distance;
}

// Dense Dijkstra selects the closest remaining vertex by a linear scan.
inline std::vector<std::optional<long long>> dijkstra_dense(
        const WeightedGraph& graph, int source) {
    shortest_path_detail::check_source(graph.size(), source);
    const std::size_t n = graph.size();
    std::vector<std::optional<long long>> distance(n);
    std::vector<bool> settled(n);
    distance[source] = 0;
    for (;;) {
        std::size_t vertex = n;
        for (std::size_t candidate = 0; candidate < n; ++candidate) {
            if (!settled[candidate] && distance[candidate]
                    && (vertex == n || *distance[candidate] < *distance[vertex])) {
                vertex = candidate;
            }
        }
        if (vertex == n) break;
        settled[vertex] = true;
        for (auto [next, weight] : graph[vertex]) {
            if (weight < 0) throw std::invalid_argument("Dijkstra requires nonnegative weights");
            long long candidate = shortest_path_detail::add(*distance[vertex], weight);
            if (!distance[next] || candidate < *distance[next]) distance[next] = candidate;
        }
    }
    return distance;
}

// Queue new vertices at the back and previously processed vertices at the front.
inline std::vector<std::optional<long long>> desopo_pape(
        const WeightedGraph& graph, int source) {
    shortest_path_detail::check_source(graph.size(), source);
    enum State { unseen, queued, processed };
    std::vector<State> state(graph.size(), unseen);
    std::vector<std::size_t> path_length(graph.size());
    std::vector<std::optional<long long>> distance(graph.size());
    std::deque<int> ready{source};
    distance[source] = 0;
    state[source] = queued;
    while (!ready.empty()) {
        int vertex = ready.front();
        ready.pop_front();
        state[vertex] = processed;
        for (auto [next, weight] : graph[vertex]) {
            auto candidate = shortest_path_detail::add(*distance[vertex], weight);
            if (distance[next] && candidate >= *distance[next]) continue;
            std::size_t length = path_length[vertex] + 1;
            if (length >= graph.size()) throw std::invalid_argument("reachable negative cycle");
            path_length[next] = length;
            distance[next] = candidate;
            if (state[next] == unseen) ready.push_back(next);
            if (state[next] == processed) ready.push_front(next);
            state[next] = queued;
        }
    }
    return distance;
}

inline std::vector<int> zero_one_bfs(const WeightedGraph& graph, int source) {
    shortest_path_detail::check_source(graph.size(), source);
    std::deque<std::pair<int, int>> ready{{0, source}};
    std::vector<int> distance(graph.size(), -1);
    distance[source] = 0;
    while (!ready.empty()) {
        auto [current, vertex] = ready.front();
        ready.pop_front();
        if (current != distance[vertex]) continue;
        for (auto [next, weight] : graph[vertex]) {
            if (weight != 0 && weight != 1) {
                throw std::invalid_argument("0-1 BFS requires weights zero or one");
            }
            int candidate = current + static_cast<int>(weight);
            if (distance[next] != -1 && candidate >= distance[next]) continue;
            distance[next] = candidate;
            if (weight == 0) ready.emplace_front(candidate, next);
            else ready.emplace_back(candidate, next);
        }
    }
    return distance;
}

struct BellmanFordResult {
    std::vector<std::optional<long long>> distance;
    std::vector<bool> negative_infinite;
};

inline BellmanFordResult bellman_ford(
        int n, const std::vector<WeightedEdge>& edges, int source) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    shortest_path_detail::check_source(n, source);
    std::vector<std::vector<int>> graph(n);
    for (auto [a, b, weight] : edges) {
        graph.at(a).push_back(b);
        if (b < 0 || b >= n) throw std::out_of_range("invalid edge endpoint");
    }
    BellmanFordResult result{std::vector<std::optional<long long>>(n),
                             std::vector<bool>(n)};
    auto& [distance, negative] = result;
    distance[source] = 0;
    for (int pass = 1; pass < n; ++pass) {
        bool changed = false;
        for (auto [a, b, weight] : edges) {
            if (!distance[a]) continue;
            long long candidate = shortest_path_detail::add(*distance[a], weight);
            if (!distance[b] || candidate < *distance[b]) {
                distance[b] = candidate;
                changed = true;
            }
        }
        if (!changed) break;
    }

    std::vector<int> queue;
    for (auto [a, b, weight] : edges) {
        if (distance[a] && !negative[b]) {
            long long candidate = shortest_path_detail::add(*distance[a], weight);
            if (!distance[b] || candidate < *distance[b]) {
                negative[b] = true;
                queue.push_back(b);
            }
        }
    }
    for (std::size_t index = 0; index < queue.size(); ++index) {
        int vertex = queue[index];
        distance[vertex].reset();
        for (int next : graph[vertex]) {
            if (!negative[next]) {
                negative[next] = true;
                queue.push_back(next);
            }
        }
    }
    return result;
}

struct FloydWarshallResult {
    std::vector<std::vector<std::optional<long long>>> distance;
    std::vector<std::vector<bool>> negative_infinite;
};

inline FloydWarshallResult floyd_warshall(
        int n, const std::vector<WeightedEdge>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    FloydWarshallResult result{
        std::vector(n, std::vector<std::optional<long long>>(n)),
        std::vector(n, std::vector<bool>(n))};
    auto& [distance, negative] = result;
    for (int vertex = 0; vertex < n; ++vertex) distance[vertex][vertex] = 0;
    for (auto [a, b, weight] : edges) {
        auto& current = distance.at(a).at(b);
        if (!current || weight < *current) current = weight;
    }
    for (int pivot = 0; pivot < n; ++pivot) {
        for (int a = 0; a < n; ++a) {
            if (!distance[a][pivot]) continue;
            for (int b = 0; b < n; ++b) {
                if (!distance[pivot][b]) continue;
                long long candidate = shortest_path_detail::add(
                    *distance[a][pivot], *distance[pivot][b]);
                if (!distance[a][b] || candidate < *distance[a][b]) {
                    distance[a][b] = candidate;
                }
            }
        }
    }
    for (int pivot = 0; pivot < n; ++pivot) {
        if (*distance[pivot][pivot] >= 0) continue;
        for (int a = 0; a < n; ++a) {
            if (!distance[a][pivot]) continue;
            for (int b = 0; b < n; ++b) {
                if (distance[pivot][b]) negative[a][b] = true;
            }
        }
    }
    for (int a = 0; a < n; ++a) {
        for (int b = 0; b < n; ++b) {
            if (negative[a][b]) distance[a][b].reset();
        }
    }
    return result;
}

// Returns the directed edges of one negative cycle, in traversal order.
inline std::optional<std::vector<int>> negative_cycle_edges(
        int n, const std::vector<WeightedEdge>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    for (const auto& [a, b, weight] : edges) {
        if (a < 0 || b < 0 || a >= n || b >= n) {
            throw std::out_of_range("invalid edge endpoint");
        }
    }
    std::vector<long long> distance(n);
    std::vector<int> predecessor(n, -1);
    int updated = -1;
    for (int pass = 0; pass < n; ++pass) {
        updated = -1;
        for (int id = 0; id < static_cast<int>(edges.size()); ++id) {
            auto [a, b, weight] = edges[id];
            long long candidate = shortest_path_detail::add(distance[a], weight);
            if (candidate < distance[b]) {
                distance[b] = candidate;
                predecessor[b] = id;
                updated = b;
            }
        }
        if (updated == -1) return std::nullopt;
    }
    if (updated == -1) return std::nullopt;
    for (int step = 0; step < n; ++step) {
        updated = std::get<0>(edges[predecessor[updated]]);
    }
    std::vector<int> cycle;
    int vertex = updated;
    do {
        int edge = predecessor[vertex];
        cycle.push_back(edge);
        vertex = std::get<0>(edges[edge]);
    } while (vertex != updated);
    std::reverse(cycle.begin(), cycle.end());
    return cycle;
}

}  // namespace cp
