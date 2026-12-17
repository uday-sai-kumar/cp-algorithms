#pragma once

#include "../structures/fenwick.hpp"
#include "tree.hpp"
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace cp {

class TreePainting {
public:
    TreePainting(int n, const std::vector<std::pair<int, int>>& edges, int root = 0)
        : lca_(n, edges, root), position_(n), forward_(edges.size()),
          backward_(edges.size()), painted_(edges.size()),
          counts_(std::vector<std::int64_t>(2 * edges.size())) {
        std::vector<std::vector<std::pair<int, std::size_t>>> graph(n);
        for (std::size_t i = 0; i < edges.size(); ++i) {
            auto [u, v] = edges[i];
            graph[u].emplace_back(v, i);
            graph[v].emplace_back(u, i);
        }
        struct Frame { int vertex, parent; std::size_t incoming, next; };
        std::vector<Frame> stack{{root, root, 0, 0}};
        std::size_t time = 0;
        while (!stack.empty()) {
            auto& frame = stack.back();
            if (frame.next == graph[frame.vertex].size()) {
                if (stack.size() > 1) backward_[frame.incoming] = time++;
                stack.pop_back();
                continue;
            }
            auto [next, edge] = graph[frame.vertex][frame.next++];
            if (next == frame.parent) continue;
            forward_[edge] = time++;
            position_[next] = time;
            stack.push_back({next, frame.vertex, edge, 0});
        }
    }

    void set_painted(std::size_t edge, bool painted) {
        if (painted_.at(edge) == painted) return;
        painted_[edge] = painted;
        auto change = painted ? 1 : -1;
        counts_.add(forward_[edge], change);
        counts_.add(backward_[edge], -change);
    }

    std::int64_t path_count(int u, int v) const {
        auto ancestor = lca_.lca(u, v);
        auto prefix = [&](int vertex) { return counts_.prefix_sum(position_[vertex]); };
        return prefix(u) + prefix(v) - 2 * prefix(ancestor);
    }

private:
    EulerTourLca lca_;
    std::vector<std::size_t> position_, forward_, backward_;
    std::vector<bool> painted_;
    Fenwick counts_;
};

}  // namespace cp
