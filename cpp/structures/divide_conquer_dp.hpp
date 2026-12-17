#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {

// Minimize the sum of cost(left, right) over exactly groups nonempty
// consecutive ranges. The leftmost optimal split must be nondecreasing.
template<class Cost>
std::int64_t partition_cost(std::size_t size, std::size_t groups, Cost cost) {
    if (size == 0 && groups == 0) return 0;
    if (groups == 0 || groups > size) throw std::invalid_argument("invalid group count");
    std::vector<std::int64_t> previous;
    if (size >= previous.max_size()) throw std::length_error("size too large");
    previous.resize(size + 1);
    std::vector<std::int64_t> current(size + 1);
    for (std::size_t i = 1; i <= size; ++i) previous[i] = cost(0, i);
    for (std::size_t group = 2; group <= groups; ++group) {
        const auto fill = [&](auto&& self, std::size_t begin, std::size_t end,
                              std::size_t first_split, std::size_t last_split) -> void {
            if (begin >= end) return;
            const auto mid = begin + (end - begin) / 2;
            const auto limit = std::min(last_split, mid - 1);
            auto best_split = first_split;
            auto best = previous[best_split] + cost(best_split, mid);
            for (auto candidate = first_split + 1; candidate <= limit; ++candidate) {
                const auto score = previous[candidate] + cost(candidate, mid);
                if (score < best) {
                    best = score;
                    best_split = candidate;
                }
            }
            current[mid] = best;
            self(self, begin, mid, first_split, best_split);
            self(self, mid + 1, end, best_split, last_split);
        };
        fill(fill, group, size + 1, group - 1, size - 1);
        previous.swap(current);
    }
    return previous[size];
}

}  // namespace cp
