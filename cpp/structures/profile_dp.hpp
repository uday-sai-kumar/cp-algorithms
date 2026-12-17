#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
namespace profile_detail {

inline void fill_row(std::size_t col, std::size_t width, std::size_t occupied,
                     std::size_t next, std::vector<std::size_t>& transitions) {
    if (col == width) {
        transitions.push_back(next);
        return;
    }
    const auto bit = std::size_t{1} << col;
    if (occupied & bit) {
        fill_row(col + 1, width, occupied, next, transitions);
        return;
    }
    // A vertical domino occupies this column in the next row.
    fill_row(col + 1, width, occupied, next | bit, transitions);
    if (col + 1 < width && !(occupied & (bit << 1))) {
        fill_row(col + 2, width, occupied, next, transitions);
    }
}

}  // namespace profile_detail

inline std::uint32_t domino_tilings(std::size_t height, std::size_t width,
                                   std::uint32_t modulus = 1'000'000'007) {
    if (modulus == 0) throw std::invalid_argument("modulus must be positive");
    if (height < width) std::swap(height, width);
    if (width > 12) throw std::invalid_argument("profile width exceeds 12");
    if (width == 0) return 1 % modulus;
    if (height % 2 && width % 2) return 0;

    const auto masks = std::size_t{1} << width;
    std::vector<std::vector<std::size_t>> transitions(masks);
    for (std::size_t mask = 0; mask < masks; ++mask) {
        profile_detail::fill_row(0, width, mask, 0, transitions[mask]);
    }
    std::vector<std::uint64_t> current(masks), next(masks);
    current[0] = 1 % modulus;
    for (std::size_t row = 0; row < height; ++row) {
        std::fill(next.begin(), next.end(), 0);
        for (std::size_t mask = 0; mask < masks; ++mask) {
            if (current[mask] == 0) continue;
            for (auto successor : transitions[mask]) {
                next[successor] = (next[successor] + current[mask]) % modulus;
            }
        }
        current.swap(next);
    }
    return static_cast<std::uint32_t>(current[0]);
}

}  // namespace cp
