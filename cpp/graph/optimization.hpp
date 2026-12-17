#pragma once

#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace cp {
namespace graph_cost_detail {

using Limit = std::numeric_limits<long long>;

inline long long add(long long a, long long b) {
    if ((b > 0 && a > Limit::max() - b) || (b < 0 && a < Limit::min() - b)) {
        throw std::overflow_error("graph cost exceeds long long");
    }
    return a + b;
}

inline long long subtract(long long a, long long b) {
    if ((b > 0 && a < Limit::min() + b) || (b < 0 && a > Limit::max() + b)) {
        throw std::overflow_error("graph cost exceeds long long");
    }
    return a - b;
}

// The second operand is a positive amount of flow.
inline long long multiply(long long cost, long long amount) {
    if (cost > Limit::max() / amount || cost < Limit::min() / amount) {
        throw std::overflow_error("graph cost exceeds long long");
    }
    return cost * amount;
}

}  // namespace graph_cost_detail

struct MinCostFlowResult {
    long long flow = 0;
    long long cost = 0;
};

// Edges are (from, to, capacity, unit_cost). Initial negative cycles are excluded.
inline MinCostFlowResult minimum_cost_flow(
        int n, const std::vector<std::tuple<int, int, long long, long long>>& edges,
        int source, int sink, long long limit) {
    if (n <= 0 || source < 0 || sink < 0 || source >= n || sink >= n
            || source == sink || limit < 0) {
        throw std::invalid_argument("invalid flow request");
    }
    struct Arc {
        int from;
        int to;
        long long remaining;
        long long cost;
    };
    std::vector<Arc> arcs;
    for (auto [a, b, capacity, cost] : edges) {
        if (a < 0 || b < 0 || a >= n || b >= n) throw std::out_of_range("invalid endpoint");
        if (capacity < 0) throw std::invalid_argument("negative capacity");
        if (capacity == 0) continue;
        arcs.push_back({a, b, capacity, cost});
        arcs.push_back({b, a, 0, graph_cost_detail::subtract(0, cost)});
    }

    MinCostFlowResult result;
    while (result.flow < limit) {
        std::vector<std::optional<long long>> distance(n);
        std::vector<std::size_t> predecessor(n);
        distance[source] = 0;
        for (int pass = 0; pass < n; ++pass) {
            bool changed = false;
            for (std::size_t edge = 0; edge < arcs.size(); ++edge) {
                auto [a, b, remaining, cost] = arcs[edge];
                if (remaining == 0 || !distance[a]) continue;
                long long candidate = graph_cost_detail::add(*distance[a], cost);
                if (!distance[b] || candidate < *distance[b]) {
                    distance[b] = candidate;
                    predecessor[b] = edge;
                    changed = true;
                }
            }
            if (!changed) break;
            if (pass == n - 1) {
                throw std::invalid_argument("reachable negative-cost residual cycle");
            }
        }
        if (!distance[sink]) break;

        long long amount = limit - result.flow;
        for (int vertex = sink; vertex != source;) {
            const auto& arc = arcs[predecessor[vertex]];
            amount = std::min(amount, arc.remaining);
            vertex = arc.from;
        }
        result.cost = graph_cost_detail::add(
            result.cost, graph_cost_detail::multiply(*distance[sink], amount));
        result.flow += amount;
        for (int vertex = sink; vertex != source;) {
            std::size_t edge = predecessor[vertex];
            arcs[edge].remaining -= amount;
            arcs[edge ^ 1].remaining += amount;
            vertex = arcs[edge].from;
        }
    }
    return result;
}

struct AssignmentResult {
    long long cost = 0;
    std::vector<int> column_for_row;
};

// Find a minimum-cost injection from matrix rows to columns.
inline AssignmentResult hungarian_assignment(const std::vector<std::vector<long long>>& cost) {
    if (cost.empty()) return {};
    const std::size_t rows = cost.size();
    const std::size_t columns = cost.front().size();
    if (rows > columns || columns > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        throw std::invalid_argument("assignment needs at least as many columns as rows");
    }
    for (const auto& row : cost) {
        if (row.size() != columns) throw std::invalid_argument("ragged cost matrix");
    }

    std::vector<long long> row_price(rows + 1), column_price(columns + 1);
    std::vector<std::size_t> matched(columns + 1), parent_column(columns + 1);
    for (std::size_t row = 1; row <= rows; ++row) {
        matched[0] = row;
        std::size_t current = 0;
        std::vector<std::optional<long long>> slack(columns + 1);
        std::vector<bool> used(columns + 1);
        do {
            used[current] = true;
            std::size_t active_row = matched[current], next = 0;
            std::optional<long long> delta;
            for (std::size_t column = 1; column <= columns; ++column) {
                if (used[column]) continue;
                long long reduced = graph_cost_detail::subtract(
                    graph_cost_detail::subtract(cost[active_row - 1][column - 1],
                                                row_price[active_row]),
                    column_price[column]);
                if (!slack[column] || reduced < *slack[column]) {
                    slack[column] = reduced;
                    parent_column[column] = current;
                }
                if (!delta || *slack[column] < *delta) {
                    delta = slack[column];
                    next = column;
                }
            }
            for (std::size_t column = 0; column <= columns; ++column) {
                if (used[column]) {
                    row_price[matched[column]] =
                        graph_cost_detail::add(row_price[matched[column]], *delta);
                    if (column != 0) {
                        column_price[column] =
                            graph_cost_detail::subtract(column_price[column], *delta);
                    }
                } else if (slack[column]) {
                    slack[column] = graph_cost_detail::subtract(*slack[column], *delta);
                }
            }
            current = next;
        } while (matched[current] != 0);

        while (current != 0) {
            std::size_t previous = parent_column[current];
            matched[current] = matched[previous];
            current = previous;
        }
    }
    AssignmentResult result{0, std::vector<int>(rows)};
    for (std::size_t column = 1; column <= columns; ++column) {
        if (matched[column] != 0) {
            std::size_t row = matched[column] - 1;
            result.column_for_row[row] = static_cast<int>(column - 1);
            result.cost = graph_cost_detail::add(result.cost, cost[row][column - 1]);
        }
    }
    return result;
}

}  // namespace cp
