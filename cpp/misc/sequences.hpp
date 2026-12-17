#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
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

inline std::int64_t kth_smallest(std::vector<std::int64_t> values, std::size_t k) {
    if (k >= values.size()) throw std::out_of_range("invalid order statistic");
    const auto position = values.begin() + k;
    std::nth_element(values.begin(), position, values.end());
    return *position;
}

}  // namespace cp
