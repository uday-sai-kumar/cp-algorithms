#include "graph/flow_assignment.hpp"
#include "graph/flow_connectivity.hpp"
#include "graph/mpm.hpp"
#include "graph/preflow.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

int main() {
    std::mt19937 rng(8780);
    for (int n = 2; n <= 8; ++n) {
        for (int trial = 0; trial < 180; ++trial) {
            std::vector<cp::CapacityEdge> edges;
            cp::Dinic network(n);
            for (auto count = rng() % 60; count > 0; --count) {
                const auto a = static_cast<int>(rng() % n);
                const auto b = static_cast<int>(rng() % n);
                const auto cap = static_cast<long long>(rng() % 31);
                edges.emplace_back(a, b, cap);
                network.add_edge(a, b, cap);
            }
            const int source = static_cast<int>(rng() % n);
            const int sink = (source + 1 + static_cast<int>(rng() % (n - 1))) % n;
            auto expected = std::numeric_limits<long long>::max();
            for (int mask = 0; mask < (1 << n); ++mask) {
                if ((mask >> source & 1) == 0 || (mask >> sink & 1) != 0) continue;
                long long cut = 0;
                for (const auto& [a, b, cap] : edges) {
                    if ((mask >> a & 1) != 0 && (mask >> b & 1) == 0) cut += cap;
                }
                expected = std::min(expected, cut);
            }
            assert(expected == network.max_flow(source, sink));
            assert(expected == cp::push_relabel_flow(n, edges, source, sink));
            assert(expected == cp::highest_label_flow(n, edges, source, sink));
            assert(expected == cp::mpm_flow(n, edges, source, sink));
        }
    }
    const auto limit = std::numeric_limits<long long>::max();
    assert(cp::mpm_flow(2, {{0, 1, limit}}, 0, 1) == limit);
    assert(cp::push_relabel_flow(2, {{0, 1, limit}}, 0, 1) == limit);
    assert(cp::highest_label_flow(2, {{0, 1, limit}}, 0, 1) == limit);
    bool overflow = false;
    try {
        cp::mpm_flow(2, {{0, 1, limit}, {0, 1, 1}}, 0, 1);
    } catch (const std::overflow_error&) {
        overflow = true;
    }
    assert(overflow);

    const std::vector<std::vector<long long>> costs{{-3, 1, 4}, {1, 7, 2}};
    assert(cp::flow_assignment_cost(costs) == -1);
    const auto assignment = cp::flow_assignment(costs);
    assert(assignment.cost == -1 && (assignment.column_for_row == std::vector{0, 2}));
    const auto tied = cp::flow_assignment({{0, 0, 0}, {0, 0, 0}});
    assert((tied.column_for_row == std::vector{0, 1}));
    assert(cp::flow_assignment({}).column_for_row.empty());
    for (int trial = 0; trial < 80; ++trial) {
        std::vector<std::vector<long long>> matrix(3, std::vector<long long>(4));
        for (auto& row : matrix) {
            for (auto& value : row) value = static_cast<long long>(rng() % 23) - 11;
        }
        assert(cp::flow_assignment_cost(matrix) == cp::hungarian_assignment(matrix).cost);
        const auto recovered = cp::flow_assignment(matrix);
        assert(recovered.cost == cp::hungarian_assignment(matrix).cost);
    }

    assert(cp::edge_connectivity(3, {{0, 1}, {1, 2}, {2, 0}}) == 2);
    assert(cp::edge_connectivity(2, {{0, 1}, {0, 1}, {0, 0}}) == 2);
    assert(cp::edge_connectivity(3, {{0, 1}}) == 0);
    assert(cp::vertex_connectivity(4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}}) == 2);
    assert(cp::vertex_connectivity(4, {{0, 1}, {1, 2}, {1, 3}}) == 1);
    assert(cp::vertex_connectivity(3, {{0, 1}, {1, 2}, {2, 0}}) == 2);
    assert(cp::vertex_connectivity(3, {{0, 1}}) == 0);
    assert(cp::vertex_connectivity(1, {}) == 0);
    std::cout << "Advanced flow tests passed\n";
}
