#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
namespace profile_detail {

// docs:begin row-transitions-recursive
inline std::vector<std::size_t> row_transitions(std::size_t width, std::size_t occupied) {
    std::vector<std::size_t> transitions;
    const auto fill = [&](auto&& visit, std::size_t col, std::size_t next) -> void {
        if (col == width) {
            transitions.push_back(next);
            return;
        }
        const auto bit = std::size_t{1} << col;
        if (occupied & bit) {
            visit(visit, col + 1, next);
            return;
        }
        // A vertical domino occupies this column in the next row.
        visit(visit, col + 1, next | bit);
        if (col + 1 < width && !(occupied & (bit << 1))) {
            visit(visit, col + 2, next);
        }
    };
    fill(fill, 0, 0);
    return transitions;
}
// docs:end row-transitions-recursive

// docs:begin row-transitions-iterative
inline std::vector<std::size_t> row_transitions_iterative(std::size_t width,
                                                         std::size_t occupied) {
    std::vector<std::size_t> transitions;
    std::vector<std::pair<std::size_t, std::size_t>> stack{{0, 0}};
    while (!stack.empty()) {
        const auto [col, next] = stack.back();
        stack.pop_back();
        if (col == width) {
            transitions.push_back(next);
            continue;
        }
        const auto bit = std::size_t{1} << col;
        if (occupied & bit) {
            stack.emplace_back(col + 1, next);
            continue;
        }
        if (col + 1 < width && !(occupied & (bit << 1))) {
            stack.emplace_back(col + 2, next);
        }
        stack.emplace_back(col + 1, next | bit);
    }
    return transitions;
}
// docs:end row-transitions-iterative

template<class Transitions>
std::uint32_t count_tilings(std::size_t height, std::size_t width,
                            std::uint32_t modulus, Transitions build_row) {
    if (modulus == 0) throw std::invalid_argument("modulus must be positive");
    if (height < width) std::swap(height, width);
    if (width > 12) throw std::invalid_argument("profile width exceeds 12");
    if (width == 0) return 1 % modulus;
    if (height % 2 && width % 2) return 0;

    const auto masks = std::size_t{1} << width;
    std::vector<std::vector<std::size_t>> transitions(masks);
    for (std::size_t mask = 0; mask < masks; ++mask) {
        transitions[mask] = build_row(width, mask);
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

}  // namespace profile_detail

inline std::uint32_t domino_tilings(std::size_t height, std::size_t width,
                                   std::uint32_t modulus = 1'000'000'007) {
    return profile_detail::count_tilings(height, width, modulus, profile_detail::row_transitions);
}

inline std::uint32_t domino_tilings_iterative(std::size_t height, std::size_t width,
                                             std::uint32_t modulus = 1'000'000'007) {
    return profile_detail::count_tilings(height, width, modulus,
                                         profile_detail::row_transitions_iterative);
}

}  // namespace cp
