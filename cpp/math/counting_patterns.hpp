#pragma once

#include "combinatorial_counts.hpp"
#include "congruences.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {
// Count positive integers <= limit divisible by at least one given divisor.
inline std::uint64_t count_multiples(std::uint64_t limit,
                                      std::vector<std::uint64_t> divisors) {
    if (std::ranges::find(divisors, 0) != divisors.end()) {
        throw std::invalid_argument("divisors must be positive");
    }
    std::ranges::sort(divisors);
    auto unique = std::ranges::unique(divisors);
    divisors.erase(unique.begin(), unique.end());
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
