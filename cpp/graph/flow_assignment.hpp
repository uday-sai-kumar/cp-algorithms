#pragma once

#include "optimization.hpp"

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace cp {
namespace flow_assignment_detail {

inline std::size_t check_assignment_shape(const std::vector<std::vector<long long>>& cost) {
    if (cost.empty()) return 0;
    const auto columns = cost.front().size();
    constexpr auto limit = static_cast<std::size_t>(std::numeric_limits<int>::max());
    if (cost.size() > columns || columns > limit - 2 || cost.size() > limit - 2 - columns) {
        throw std::invalid_argument("invalid assignment dimensions");
    }
    for (const auto& row : cost) {
        if (row.size() != columns) throw std::invalid_argument("ragged cost matrix");
    }
    return columns;
}

inline long long suffix_cost(const std::vector<std::vector<long long>>& cost,
                             std::size_t first, const std::vector<bool>& available) {
    if (first == cost.size()) return 0;
    const auto rows = static_cast<int>(cost.size() - first);
    const auto columns = static_cast<int>(available.size());
    const int source = rows + columns, sink = source + 1;
    std::vector<std::tuple<int, int, long long, long long>> edges;
    for (int row = 0; row < rows; ++row) {
        edges.emplace_back(source, row, 1, 0);
        for (int col = 0; col < columns; ++col) {
            if (available[col]) edges.emplace_back(row, rows + col, 1, cost[first + row][col]);
        }
    }
    for (int col = 0; col < columns; ++col) {
        if (available[col]) edges.emplace_back(rows + col, sink, 1, 0);
    }
    const auto answer = minimum_cost_flow(sink + 1, edges, source, sink, rows);
    if (answer.flow != rows) throw std::logic_error("complete assignment should be feasible");
    return answer.cost;
}
}  // namespace flow_assignment_detail

inline long long flow_assignment_cost(const std::vector<std::vector<long long>>& cost) {
    const auto columns = flow_assignment_detail::check_assignment_shape(cost);
    return flow_assignment_detail::suffix_cost(cost, 0, std::vector<bool>(columns, true));
}

// The cost-only flow solver does not expose edge flows. Re-optimize suffixes
// to recover the lexicographically first optimum when the selected columns matter.
inline AssignmentResult flow_assignment(const std::vector<std::vector<long long>>& cost) {
    const auto columns = flow_assignment_detail::check_assignment_shape(cost);
    std::vector<bool> available(columns, true);
    auto remaining = flow_assignment_detail::suffix_cost(cost, 0, available);
    AssignmentResult result{remaining, {}};
    for (std::size_t row = 0; row < cost.size(); ++row) {
        bool matched = false;
        for (std::size_t col = 0; col < columns; ++col) {
            if (!available[col]) continue;
            available[col] = false;
            const auto tail = flow_assignment_detail::suffix_cost(cost, row + 1, available);
            if (graph_cost_detail::add(cost[row][col], tail) == remaining) {
                result.column_for_row.push_back(static_cast<int>(col));
                remaining = tail;
                matched = true;
                break;
            }
            available[col] = true;
        }
        if (!matched) throw std::logic_error("no optimal suffix candidate");
    }
    return result;
}
}  // namespace cp
