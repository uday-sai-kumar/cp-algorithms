#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

// Returns the increasing original indices of one optimal subsequence.
inline std::vector<std::size_t> lis_indices(const std::vector<std::int64_t>& values,
                                            bool strict = true) {
    std::vector<std::int64_t> tails;
    std::vector<std::size_t> last;
    const auto end = values.size();
    std::vector<std::size_t> predecessor(end, end);
    for (std::size_t i = 0; i < end; ++i) {
        auto position = strict ? std::lower_bound(tails.begin(), tails.end(), values[i])
                               : std::upper_bound(tails.begin(), tails.end(), values[i]);
        const auto length_index = static_cast<std::size_t>(position - tails.begin());
        if (length_index > 0) predecessor[i] = last[length_index - 1];
        if (position == tails.end()) {
            tails.push_back(values[i]);
            last.push_back(i);
        } else {
            *position = values[i];
            last[length_index] = i;
        }
    }
    std::vector<std::size_t> answer;
    if (!last.empty()) {
        for (auto i = last.back(); i != end; i = predecessor[i]) answer.push_back(i);
    }
    std::reverse(answer.begin(), answer.end());
    return answer;
}

// docs:begin subsequence-length-iterative
inline std::size_t lis_length_iterative(const std::vector<std::int64_t>& values,
                                        bool strict = true) {
    std::vector<std::size_t> ending(values.size(), 1);
    std::size_t longest = 0;
    for (std::size_t i = 0; i < values.size(); ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            if (strict ? values[j] < values[i] : values[j] <= values[i]) {
                ending[i] = std::max(ending[i], ending[j] + 1);
            }
        }
        longest = std::max(longest, ending[i]);
    }
    return longest;
}
// docs:end subsequence-length-iterative

// docs:begin subsequence-length-recursive
inline std::size_t lis_length_recursive(const std::vector<std::int64_t>& values,
                                        bool strict = true) {
    std::vector<std::size_t> ending(values.size());
    const auto solve = [&](auto&& visit, std::size_t i) -> std::size_t {
        if (ending[i] != 0) return ending[i];
        std::size_t best = 1;
        for (std::size_t j = 0; j < i; ++j) {
            if (strict ? values[j] < values[i] : values[j] <= values[i]) {
                best = std::max(best, visit(visit, j) + 1);
            }
        }
        ending[i] = best;
        return best;
    };

    std::size_t longest = 0;
    for (std::size_t i = values.size(); i > 0; --i) {
        longest = std::max(longest, solve(solve, i - 1));
    }
    return longest;
}
// docs:end subsequence-length-recursive

}  // namespace cp
