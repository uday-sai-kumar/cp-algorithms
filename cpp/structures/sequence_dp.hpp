#pragma once

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

// docs:begin edit-distance-iterative
inline std::size_t edit_distance(std::string_view a, std::string_view b) {
    if (a.size() < b.size()) std::swap(a, b);
    std::vector<std::size_t> row(b.size() + 1);
    std::iota(row.begin(), row.end(), std::size_t{0});
    for (char x : a) {
        auto diagonal = row[0]++;
        for (std::size_t j = 1; j < row.size(); ++j) {
            const auto above = row[j];
            row[j] = std::min({row[j - 1] + 1, above + 1,
                               diagonal + (x != b[j - 1])});
            diagonal = above;
        }
    }
    return row.back();
}
// docs:end edit-distance-iterative

// docs:begin edit-distance-recursive
inline std::size_t edit_distance_recursive(std::string_view a, std::string_view b) {
    if (a.empty()) return b.size();
    if (b.empty()) return a.size();
    std::vector memo(a.size(), std::vector<std::optional<std::size_t>>(b.size()));
    const auto solve = [&](auto&& visit, std::size_t i, std::size_t j) -> std::size_t {
        if (i == a.size()) return b.size() - j;
        if (j == b.size()) return a.size() - i;
        auto& answer = memo[i][j];
        if (answer) return *answer;
        const auto diagonal = visit(visit, i + 1, j + 1);
        answer = a[i] == b[j] ? diagonal : 1 + std::min({diagonal,
            visit(visit, i + 1, j), visit(visit, i, j + 1)});
        return *answer;
    };
    return solve(solve, 0, 0);
}
// docs:end edit-distance-recursive

// docs:begin lcs-length-iterative
inline std::size_t lcs_length(std::string_view a, std::string_view b) {
    if (a.size() < b.size()) std::swap(a, b);
    std::vector<std::size_t> row(b.size() + 1);
    for (char x : a) {
        std::size_t diagonal = 0;
        for (std::size_t j = 1; j < row.size(); ++j) {
            const auto above = row[j];
            row[j] = x == b[j - 1] ? diagonal + 1 : std::max(above, row[j - 1]);
            diagonal = above;
        }
    }
    return row.back();
}
// docs:end lcs-length-iterative

// docs:begin lcs-length-recursive
inline std::size_t lcs_length_recursive(std::string_view a, std::string_view b) {
    if (a.empty() || b.empty()) return 0;
    std::vector memo(a.size(), std::vector<std::optional<std::size_t>>(b.size()));
    const auto solve = [&](auto&& visit, std::size_t i, std::size_t j) -> std::size_t {
        if (i == a.size() || j == b.size()) return 0;
        auto& answer = memo[i][j];
        if (answer) return *answer;
        answer = a[i] == b[j] ? 1 + visit(visit, i + 1, j + 1)
                              : std::max(visit(visit, i + 1, j), visit(visit, i, j + 1));
        return *answer;
    };
    return solve(solve, 0, 0);
}
// docs:end lcs-length-recursive

}  // namespace cp
