#pragma once

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {
inline unsigned bit_count(std::uint64_t value) {
    unsigned result = 0;
    while (value != 0) {
        value &= value - 1;
        ++result;
    }
    return result;
}

inline bool is_power_of_two(std::uint64_t value) {
    return value != 0 && (value & (value - 1)) == 0;
}

inline std::uint64_t lowest_set_bit(std::uint64_t value) {
    return value & (std::uint64_t{0} - value);
}

inline std::uint64_t gray_encode(std::uint64_t value) {
    return value ^ (value >> 1);
}

inline std::uint64_t gray_decode(std::uint64_t gray) {
    std::uint64_t decoded = 0;
    for (; gray != 0; gray >>= 1) decoded ^= gray;
    return decoded;
}

// Visit submasks in descending numeric order, including zero.
template<class Visitor>
void for_each_submask(std::uint64_t mask, Visitor visit) {
    for (auto submask = mask; ; submask = (submask - 1) & mask) {
        visit(submask);
        if (submask == 0) break;
    }
}

// Advance a sorted selection from [0, n) in place. Leave the last one intact.
inline bool next_combination(std::vector<std::size_t>& selection, std::size_t n) {
    const auto k = selection.size();
    if (k > n) throw std::invalid_argument("too many indices");
    for (std::size_t i = 0; i < k; ++i) {
        if (selection[i] >= n || (i > 0 && selection[i - 1] >= selection[i])) {
            throw std::invalid_argument("indices must be strictly increasing in [0,n)");
        }
    }
    for (auto end = k; end > 0; --end) {
        const auto i = end - 1;
        if (selection[i] == n - k + i) continue;
        ++selection[i];
        for (auto j = i + 1; j < k; ++j) selection[j] = selection[j - 1] + 1;
        return true;
    }
    return false;
}
}  // namespace cp
