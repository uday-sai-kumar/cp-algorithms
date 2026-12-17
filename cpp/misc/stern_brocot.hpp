#pragma once

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

using RationalRun = std::pair<char, std::uint64_t>;
using NonnegativeFraction = std::pair<std::uint64_t, std::uint64_t>;

inline std::vector<RationalRun> stern_brocot_path(std::uint64_t numerator,
                                                  std::uint64_t denominator) {
    if (numerator == 0 || denominator == 0) {
        throw std::invalid_argument("expected positive rational");
    }
    std::vector<RationalRun> path;
    while (numerator != denominator) {
        if (numerator < denominator) {
            const auto steps = (denominator - 1) / numerator;
            path.emplace_back('L', steps);
            denominator -= steps * numerator;
        } else {
            const auto steps = (numerator - 1) / denominator;
            path.emplace_back('R', steps);
            numerator -= steps * denominator;
        }
    }
    return path;
}

inline NonnegativeFraction stern_brocot_decode(const std::vector<RationalRun>& path) {
    std::uint64_t numerator = 1, denominator = 1;
    for (auto it = path.rbegin(); it != path.rend(); ++it) {
        const auto [direction, steps] = *it;
        if ((direction != 'L' && direction != 'R') || steps == 0) {
            throw std::invalid_argument("invalid run");
        }
        auto& growing = direction == 'R' ? numerator : denominator;
        const auto fixed = direction == 'R' ? denominator : numerator;
        if (steps > (std::numeric_limits<std::uint64_t>::max() - growing) / fixed) {
            throw std::overflow_error("fraction exceeds uint64");
        }
        growing += steps * fixed;
    }
    return {numerator, denominator};
}

inline std::vector<NonnegativeFraction> farey_sequence(std::uint32_t order) {
    if (order == 0) throw std::invalid_argument("expected positive order");
    std::vector<NonnegativeFraction> sequence{{0, 1}};
    std::uint64_t a = 0, b = 1, c = 1, d = order;
    while (true) {
        sequence.emplace_back(c, d);
        if (c == d) break;
        const auto steps = (order + b) / d;
        const auto numerator = steps * c - a;
        const auto denominator = steps * d - b;
        a = c;
        b = d;
        c = numerator;
        d = denominator;
    }
    return sequence;
}

}  // namespace cp
