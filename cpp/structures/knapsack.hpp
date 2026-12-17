#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

namespace cp {

using KnapsackItem = std::pair<std::size_t, std::int64_t>;

// docs:begin best-value-iterative
inline std::int64_t knapsack(const std::vector<KnapsackItem>& items,
                             std::size_t capacity, bool unbounded = false) {
    std::vector<std::int64_t> best;
    if (capacity >= best.max_size()) throw std::length_error("capacity too large");
    best.resize(capacity + 1);
    for (auto [weight, value] : items) {
        if (weight == 0) throw std::invalid_argument("weights must be positive");
        if (weight > capacity) continue;
        if (unbounded) {
            // Ascending capacity allows the current item to be reused.
            for (std::size_t c = weight; c <= capacity; ++c) {
                best[c] = std::max(best[c], best[c - weight] + value);
            }
        } else {
            for (std::size_t c = capacity; c >= weight; --c) {
                best[c] = std::max(best[c], best[c - weight] + value);
            }
        }
    }
    return best[capacity];
}
// docs:end best-value-iterative

// docs:begin best-value-recursive
inline std::int64_t knapsack_recursive(const std::vector<KnapsackItem>& items,
                                       std::size_t capacity, bool unbounded = false) {
    for (auto [weight, value] : items) {
        if (weight == 0) throw std::invalid_argument("weights must be positive");
    }
    std::vector<std::unordered_map<std::size_t, std::int64_t>> memo(items.size());
    const auto solve = [&](auto&& visit, std::size_t item, std::size_t remaining) -> std::int64_t {
        if (item == items.size() || remaining == 0) return 0;
        auto& row = memo[item];
        if (auto entry = row.find(remaining); entry != row.end()) return entry->second;
        auto best = visit(visit, item + 1, remaining);
        const auto [weight, value] = items[item];
        if (weight <= remaining) {
            const auto next_item = unbounded ? item : item + 1;
            best = std::max(best, value + visit(visit, next_item, remaining - weight));
        }
        row.emplace(remaining, best);
        return best;
    };
    return solve(solve, 0, capacity);
}
// docs:end best-value-recursive

}  // namespace cp
