#pragma once

#include "preflow.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace cp {
// MPM phase by explicit potential recomputation. This simpler formulation
// trades the optimized edge-deletion bookkeeping for a full scan per reference.
inline long long mpm_flow(int n, const std::vector<CapacityEdge>& edges,
                          int source, int sink) {
    preflow_detail::ResidualNetwork residual(n, edges, source, sink);
    long long total = 0;
    while (true) {
        std::vector<int> level(n, -1), order{source};
        level[source] = 0;
        for (std::size_t i = 0; i < order.size(); ++i) {
            const auto from = order[i];
            for (const auto edge : residual.outgoing[from]) {
                const auto& arc = residual.arcs[edge];
                if (arc.available > 0 && level[arc.to] == -1) {
                    level[arc.to] = level[from] + 1;
                    order.push_back(arc.to);
                }
            }
        }
        if (level[sink] == -1) return total;

        std::vector<bool> alive(n);
        for (const auto vertex : order) {
            alive[vertex] = level[vertex] < level[sink] || vertex == sink;
        }

        auto route = [&](int reference, int endpoint, long long amount, bool forward) {
            std::vector<long long> pending(n);
            pending[reference] = amount;
            auto propagate = [&](int vertex) {
                if (vertex == endpoint || pending[vertex] == 0) return;
                for (const auto index : residual.outgoing[vertex]) {
                    const auto neighbor = residual.arcs[index].to;
                    if (!alive[neighbor] || level[neighbor] != level[vertex] + (forward ? 1 : -1)) {
                        continue;
                    }
                    const auto edge = forward ? index : index ^ 1U;
                    const auto sent = std::min(pending[vertex], residual.arcs[edge].available);
                    residual.push(edge, sent);
                    pending[vertex] -= sent;
                    pending[neighbor] += sent;
                    if (pending[vertex] == 0) break;
                }
                if (pending[vertex] != 0) throw std::logic_error("incomplete MPM propagation");
            };
            if (forward) {
                for (const auto vertex : order) propagate(vertex);
            } else {
                for (auto it = order.rbegin(); it != order.rend(); ++it) propagate(*it);
            }
        };

        while (alive[source] && alive[sink]) {
            std::vector<long long> incoming(n), outgoing(n);
            for (const auto from : order) {
                if (!alive[from]) continue;
                for (const auto edge : residual.outgoing[from]) {
                    const auto& arc = residual.arcs[edge];
                    if (alive[arc.to] && level[arc.to] == level[from] + 1) {
                        outgoing[from] += arc.available;
                        incoming[arc.to] += arc.available;
                    }
                }
            }
            incoming[source] = outgoing[sink] = residual.capacity_bound;
            int reference = source;
            auto minimum = std::min(incoming[source], outgoing[source]);
            for (const auto vertex : order) {
                const auto potential = std::min(incoming[vertex], outgoing[vertex]);
                if (alive[vertex] && potential < minimum) {
                    reference = vertex;
                    minimum = potential;
                }
            }
            if (minimum > 0) {
                route(reference, source, minimum, false);
                route(reference, sink, minimum, true);
                total += minimum;
            }
            alive[reference] = false;
        }
    }
}
}  // namespace cp
