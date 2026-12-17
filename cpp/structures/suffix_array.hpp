#pragma once

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

inline std::vector<std::size_t> suffix_array(std::string_view text) {
    const auto n = text.size();
    std::vector<std::size_t> order(n), rank(n), next_rank(n);
    std::iota(order.begin(), order.end(), std::size_t{0});
    for (std::size_t i = 0; i < n; ++i) rank[i] = 1 + static_cast<unsigned char>(text[i]);
    for (std::size_t width = 1; width < n;) {
        auto key = [&](std::size_t i) {
            return std::pair(rank[i], i < n - width ? rank[i + width] : 0);
        };
        std::sort(order.begin(), order.end(), [&](auto a, auto b) { return key(a) < key(b); });
        next_rank[order[0]] = 1;
        for (std::size_t i = 1; i < n; ++i) {
            next_rank[order[i]] = next_rank[order[i - 1]] + (key(order[i - 1]) != key(order[i]));
        }
        rank.swap(next_rank);
        if (rank[order.back()] == n || width > n / 2) break;
        width *= 2;
    }
    return order;
}

// Result[i] is the common prefix length of suffixes order[i] and order[i+1].
inline std::vector<std::size_t> lcp_array(std::string_view text,
                                          const std::vector<std::size_t>& order) {
    const auto n = text.size();
    if (order.size() != n) throw std::invalid_argument("suffix array length mismatch");
    if (n == 0) return {};
    std::vector<std::size_t> position(n, n), result(n - 1);
    for (std::size_t i = 0; i < n; ++i) {
        if (order[i] >= n || position[order[i]] != n) {
            throw std::invalid_argument("suffix array must be a permutation");
        }
        position[order[i]] = i;
    }
    std::size_t common = 0;
    for (std::size_t i = 0; i < n; ++i) {
        const auto rank = position[i];
        if (rank + 1 == n) {
            common = 0;
            continue;
        }
        const auto next = order[rank + 1];
        while (common < n - i && common < n - next && text[i + common] == text[next + common]) {
            ++common;
        }
        result[rank] = common;
        if (common) --common;
    }
    return result;
}

}  // namespace cp
