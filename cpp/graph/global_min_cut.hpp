#pragma once

#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace cp {

struct GlobalMinCut {
    long long weight;
    std::vector<int> side;
};

// Dense Stoer-Wagner contractions on a nonnegative undirected graph.
inline std::optional<GlobalMinCut> stoer_wagner_min_cut(
        int n, const std::vector<std::tuple<int, int, long long>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    const auto add = [](long long a, long long b) {
        if (a > std::numeric_limits<long long>::max() - b) {
            throw std::overflow_error("cut capacity exceeds long long");
        }
        return a + b;
    };
    std::vector weight(n, std::vector<long long>(n));
    for (auto [a, b, capacity] : edges) {
        if (a < 0 || b < 0 || a >= n || b >= n) throw std::out_of_range("invalid endpoint");
        if (capacity < 0) throw std::invalid_argument("negative capacity");
        if (a != b) {
            weight[a][b] = add(weight[a][b], capacity);
            weight[b][a] = weight[a][b];
        }
    }
    if (n < 2) return std::nullopt;

    std::vector<int> active(n);
    std::iota(active.begin(), active.end(), 0);
    std::vector<std::vector<int>> groups(n);
    for (int vertex : active) groups[vertex].push_back(vertex);
    std::optional<GlobalMinCut> best;
    while (active.size() > 1) {
        std::vector<long long> connection(n);
        std::vector<bool> added(n);
        int previous = -1;
        for (std::size_t step = 0; step < active.size(); ++step) {
            auto picked = active.end();
            for (auto it = active.begin(); it != active.end(); ++it) {
                if (!added[*it] && (picked == active.end() || connection[*it] > connection[*picked])) {
                    picked = it;
                }
            }
            int vertex = *picked;
            if (step + 1 == active.size()) {
                if (!best || connection[vertex] < best->weight) {
                    best = GlobalMinCut{connection[vertex], groups[vertex]};
                }
                for (int other : active) {
                    if (other == previous || other == vertex) continue;
                    weight[previous][other] = add(weight[previous][other], weight[vertex][other]);
                    weight[other][previous] = weight[previous][other];
                }
                groups[previous].insert(groups[previous].end(),
                                        groups[vertex].begin(), groups[vertex].end());
                active.erase(picked);
                break;
            }
            added[vertex] = true;
            previous = vertex;
            for (int other : active) {
                if (!added[other]) connection[other] = add(connection[other], weight[vertex][other]);
            }
        }
    }
    return best;
}

}  // namespace cp
