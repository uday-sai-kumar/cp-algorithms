#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

inline std::size_t mex(const std::vector<std::int64_t>& values) {
    std::vector<bool> present(values.size() + 1, false);
    for (auto value : values) {
        if (value >= 0 && static_cast<std::uint64_t>(value) < present.size()) {
            present[static_cast<std::size_t>(value)] = true;
        }
    }
    return static_cast<std::size_t>(
        std::find(present.begin(), present.end(), false) - present.begin());
}

struct MaximumSubarray {
    std::int64_t sum;
    std::size_t left, right;
};

// docs:begin max-subarray-iterative
inline MaximumSubarray maximum_subarray(const std::vector<std::int64_t>& values) {
    if (values.empty()) throw std::invalid_argument("expected nonempty values");
    MaximumSubarray best{values[0], 0, 1};
    std::size_t start = 0;
    std::int64_t sum = 0;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (sum < 0) {
            sum = 0;
            start = i;
        }
        sum += values[i];
        if (sum > best.sum) best = {sum, start, i + 1};
    }
    return best;
}
// docs:end max-subarray-iterative

// docs:begin max-subarray-recursive
inline MaximumSubarray maximum_subarray_recursive(const std::vector<std::int64_t>& values) {
    if (values.empty()) throw std::invalid_argument("expected nonempty values");
    struct Segment {
        std::int64_t total;
        MaximumSubarray prefix, suffix, best;
    };
    const auto better = [](MaximumSubarray a, MaximumSubarray b) {
        if (a.sum != b.sum) return a.sum > b.sum ? a : b;
        if (a.right != b.right) return a.right < b.right ? a : b;
        return a.left < b.left ? a : b;
    };
    const auto solve = [&](const auto& self, std::size_t lo, std::size_t hi) -> Segment {
        if (hi - lo == 1) {
            const MaximumSubarray one{values[lo], lo, hi};
            return {one.sum, one, one, one};
        }
        const auto mid = lo + (hi - lo) / 2;
        const auto a = self(self, lo, mid);
        const auto b = self(self, mid, hi);
        return {
            a.total + b.total,
            better(a.prefix, {a.total + b.prefix.sum, lo, b.prefix.right}),
            better(b.suffix, {a.suffix.sum + b.total, a.suffix.left, hi}),
            better(better(a.best, b.best),
                   {a.suffix.sum + b.prefix.sum, a.suffix.left, b.prefix.right}),
        };
    };
    return solve(solve, 0, values.size()).best;
}
// docs:end max-subarray-recursive

inline std::int64_t kth_smallest(std::vector<std::int64_t> values, std::size_t k) {
    if (k >= values.size()) throw std::out_of_range("invalid order statistic");
    const auto position = values.begin() + k;
    std::nth_element(values.begin(), position, values.end());
    return *position;
}

namespace sequence_detail {

inline std::pair<std::size_t, std::size_t> partition_around(
    std::vector<std::int64_t>& values, std::size_t lo, std::size_t hi, std::int64_t pivot) {
    const auto begin = values.begin();
    const auto first = std::partition(begin + lo, begin + hi, [=](auto value) { return value < pivot; });
    const auto last = std::partition(first, begin + hi, [=](auto value) { return value == pivot; });
    return {first - begin, last - begin};
}

}  // namespace sequence_detail

// docs:begin quickselect-iterative
inline std::int64_t quickselect_iterative(std::vector<std::int64_t> values, std::size_t k,
                                          std::uint64_t seed = 1) {
    if (k >= values.size()) throw std::out_of_range("invalid order statistic");
    std::mt19937_64 random(seed);
    std::size_t lo = 0, hi = values.size();
    for (;;) {
        const auto pivot = values[std::uniform_int_distribution<std::size_t>(lo, hi - 1)(random)];
        const auto [first, last] = sequence_detail::partition_around(values, lo, hi, pivot);
        if (k < first) hi = first;
        else if (k >= last) lo = last;
        else return pivot;
    }
}
// docs:end quickselect-iterative

// docs:begin quickselect-recursive
inline std::int64_t quickselect_recursive(std::vector<std::int64_t> values, std::size_t k,
                                          std::uint64_t seed = 1) {
    if (k >= values.size()) throw std::out_of_range("invalid order statistic");
    std::mt19937_64 random(seed);
    const auto select = [&](const auto& self, std::size_t lo, std::size_t hi) -> std::int64_t {
        const auto pivot = values[std::uniform_int_distribution<std::size_t>(lo, hi - 1)(random)];
        const auto [first, last] = sequence_detail::partition_around(values, lo, hi, pivot);
        if (k < first) return self(self, lo, first);
        if (k >= last) return self(self, last, hi);
        return pivot;
    };
    return select(select, 0, values.size());
}
// docs:end quickselect-recursive

}  // namespace cp
