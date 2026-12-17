#pragma once

#include "combinatorial_counts.hpp"
#include "congruences.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {
namespace math_detail {
inline void normalize_divisors(std::vector<std::uint64_t>& divisors) {
    if (std::ranges::find(divisors, 0) != divisors.end()) {
        throw std::invalid_argument("divisors must be positive");
    }
    std::ranges::sort(divisors);
    auto unique = std::ranges::unique(divisors);
    divisors.erase(unique.begin(), unique.end());
}
}  // namespace math_detail

// docs:begin inclusion-exclusion-recursive
// Count positive integers <= limit divisible by at least one given divisor.
inline std::uint64_t count_multiples(std::uint64_t limit,
                                     std::vector<std::uint64_t> divisors) {
    math_detail::normalize_divisors(divisors);
    auto count = [&](auto&& self, std::uint64_t base, std::size_t start) -> std::uint64_t {
        std::uint64_t result = 0;
        for (auto i = start; i < divisors.size(); ++i) {
            const auto factor = divisors[i] / gcd_euclid(divisors[i], base);
            if (factor > limit / base) continue;
            const auto lcm = base * factor;
            // Assign an integer to its last matching divisor. The subtraction
            // removes all later matches without a signed intermediate sum.
            result += limit / lcm - self(self, lcm, i + 1);
        }
        return result;
    };
    return count(count, 1, 0);
}
// docs:end inclusion-exclusion-recursive

// docs:begin inclusion-exclusion-iterative
inline std::uint64_t count_multiples_iterative(std::uint64_t limit,
                                               std::vector<std::uint64_t> divisors) {
    math_detail::normalize_divisors(divisors);
    struct Frame {
        std::uint64_t lcm;
        std::size_t next_divisor;
        std::uint64_t covered = 0;
    };
    std::vector<Frame> pending{{1, 0}};
    while (true) {
        auto& frame = pending.back();
        if (frame.next_divisor == divisors.size()) {
            const auto completed = frame;
            pending.pop_back();
            if (pending.empty()) return completed.covered;
            // Count the multiples of this LCM that have no later match.
            pending.back().covered += limit / completed.lcm - completed.covered;
            continue;
        }
        const auto divisor = divisors[frame.next_divisor++];
        const auto factor = divisor / gcd_euclid(frame.lcm, divisor);
        // The LCM would contribute nothing if its product exceeded the limit.
        if (factor <= limit / frame.lcm) {
            pending.push_back({frame.lcm * factor, frame.next_divisor});
        }
    }
}
// docs:end inclusion-exclusion-iterative

inline std::uint64_t rotational_necklaces(std::uint64_t beads, std::uint64_t colors,
                                           std::uint64_t modulus) {
    if (beads == 0 || modulus == 0) {
        throw std::invalid_argument("need positive bead count and modulus");
    }
    const auto inverse = mod_inverse(beads, modulus);
    if (!inverse) throw std::invalid_argument("bead count must be invertible modulo modulus");
    std::uint64_t sum = 0;
    for (std::uint64_t shift = 0; shift < beads; ++shift) {
        const auto fixed = pow_mod(colors, gcd_euclid(beads, shift), modulus);
        sum = math_detail::add_reduced(sum, fixed, modulus);
    }
    return mul_mod(sum, *inverse, modulus);
}

inline std::uint64_t weak_compositions(std::uint64_t total, std::uint64_t bins) {
    if (bins == 0) return total == 0 ? 1 : 0;
    const auto slots = math_detail::checked_sum(total, bins - 1);
    return binomial(slots, bins - 1);
}

inline std::uint64_t positive_compositions(std::uint64_t total, std::uint64_t bins) {
    return total < bins ? 0 : weak_compositions(total - bins, bins);
}
}  // namespace cp
