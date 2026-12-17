#pragma once

#include "modular_power.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {
inline std::uint64_t bishop_placements(std::size_t board, std::size_t count,
                                        std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    if (count == 0) return 1 % modulus;
    if (board < 2) return count == 1 && board == 1 ? 1 % modulus : 0;
    if (board > std::numeric_limits<std::size_t>::max() / 2 + 1) {
        throw std::length_error("diagonal count overflow");
    }
    const auto diagonals = board + (board - 1);
    if (count >= diagonals) return 0;
    std::array<std::vector<std::size_t>, 2> lengths;
    for (std::size_t d = 0; d < diagonals; ++d) {
        lengths[d % 2].push_back(std::min(d + 1, diagonals - d));
    }
    std::array<std::vector<std::uint64_t>, 2> ways;
    for (std::size_t color = 0; color < ways.size(); ++color) {
        auto& dp = ways[color];
        dp.resize(count + 1);
        dp[0] = 1 % modulus;
        std::ranges::sort(lengths[color]);
        for (const auto length : lengths[color]) {
            for (auto k = std::min(count, length); k > 0; --k) {
                const auto take = mul_mod(dp[k - 1], length - (k - 1), modulus);
                dp[k] = math_detail::add_reduced(dp[k], take, modulus);
            }
        }
    }
    std::uint64_t result = 0;
    for (std::size_t a = 0; a <= count; ++a) {
        const auto split = mul_mod(ways[0][a], ways[1][count - a], modulus);
        result = math_detail::add_reduced(result, split, modulus);
    }
    return result;
}
}  // namespace cp
