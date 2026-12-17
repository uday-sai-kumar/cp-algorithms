#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {
namespace partition_detail {

template<class Cost>
std::size_t compute_mid(std::size_t mid, std::size_t first_split, std::size_t last_split,
                        const std::vector<std::int64_t>& previous,
                        std::vector<std::int64_t>& current, Cost& cost) {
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
    return best_split;
}

// docs:begin partition-row-recursive
template<class Cost>
void fill_row(std::size_t begin, std::size_t end,
              std::size_t first_split, std::size_t last_split,
              const std::vector<std::int64_t>& previous,
              std::vector<std::int64_t>& current, Cost& cost) {
    if (begin >= end) return;
    const auto mid = begin + (end - begin) / 2;
    const auto split = compute_mid(mid, first_split, last_split, previous, current, cost);
    fill_row(begin, mid, first_split, split, previous, current, cost);
    fill_row(mid + 1, end, split, last_split, previous, current, cost);
}
// docs:end partition-row-recursive

// docs:begin partition-row-iterative
template<class Cost>
void fill_row_iterative(std::size_t begin, std::size_t end,
                        std::size_t first_split, std::size_t last_split,
                        const std::vector<std::int64_t>& previous,
                        std::vector<std::int64_t>& current, Cost& cost) {
    struct Interval { std::size_t begin, end, first_split, last_split; };
    std::vector<Interval> stack{{begin, end, first_split, last_split}};
    while (!stack.empty()) {
        const auto interval = stack.back();
        stack.pop_back();
        const auto [left, right, first, last] = interval;
        if (left >= right) continue;
        const auto mid = left + (right - left) / 2;
        const auto split = compute_mid(mid, first, last, previous, current, cost);
        stack.push_back({mid + 1, right, split, last});
        stack.push_back({left, mid, first, split});
    }
}
// docs:end partition-row-iterative

template<bool iterative, class Cost>
std::int64_t partition_cost(std::size_t size, std::size_t groups, Cost& cost) {
    if (size == 0 && groups == 0) return 0;
    if (groups == 0 || groups > size) throw std::invalid_argument("invalid group count");
    std::vector<std::int64_t> previous;
    if (size >= previous.max_size()) throw std::length_error("size too large");
    previous.resize(size + 1);
    std::vector<std::int64_t> current(size + 1);
    for (std::size_t i = 1; i <= size; ++i) previous[i] = cost(0, i);
    for (std::size_t group = 2; group <= groups; ++group) {
        if constexpr (iterative) {
            fill_row_iterative(group, size + 1, group - 1, size - 1, previous, current, cost);
        } else {
            fill_row(group, size + 1, group - 1, size - 1, previous, current, cost);
        }
        previous.swap(current);
    }
    return previous[size];
}

}  // namespace partition_detail

// Minimize the sum of cost(left, right) over exactly groups nonempty
// consecutive ranges. The leftmost optimal split must be nondecreasing.
template<class Cost>
std::int64_t partition_cost(std::size_t size, std::size_t groups, Cost cost) {
    return partition_detail::partition_cost<false>(size, groups, cost);
}

template<class Cost>
std::int64_t partition_cost_iterative(std::size_t size, std::size_t groups, Cost cost) {
    return partition_detail::partition_cost<true>(size, groups, cost);
}

}  // namespace cp
