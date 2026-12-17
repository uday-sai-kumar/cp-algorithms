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

}  // namespace cp
