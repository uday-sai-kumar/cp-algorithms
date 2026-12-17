#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

using KnapsackItem = std::pair<std::size_t, std::int64_t>;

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

}  // namespace cp
