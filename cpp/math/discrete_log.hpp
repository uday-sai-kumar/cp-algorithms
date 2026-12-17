#pragma once

#include "congruences.hpp"

#include <cstdint>
#include <optional>
#include <stdexcept>
#include <unordered_map>

namespace cp {
// Return the smallest x >= 0 satisfying base^x == target (mod modulus).
// The base must be a unit modulo modulus. Practical limits are memory-bound.
inline std::optional<std::uint64_t> discrete_log_coprime(
    std::uint64_t base, std::uint64_t target, std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    if (modulus == 1) return 0;
    base %= modulus;
    target %= modulus;
    const auto inverse = mod_inverse(base, modulus);
    if (!inverse) throw std::invalid_argument("base and modulus must be coprime");
    if (target == 1) return 0;
    if (gcd_euclid(target, modulus) != 1) return std::nullopt;

    std::uint64_t low = 0, high = std::uint64_t{1} << 32;
    while (high - low > 1) {
        const auto mid = low + (high - low) / 2;
        if (mid <= modulus / mid) low = mid;
        else high = mid;
    }
    const auto step = low * low == modulus ? low : low + 1;
    std::unordered_map<std::uint64_t, std::uint64_t> baby;
    std::uint64_t value = 1;
    for (std::uint64_t j = 0; j < step; ++j) {
        baby.try_emplace(value, j);
        value = mul_mod(value, base, modulus);
    }
    const auto jump = pow_mod(*inverse, step, modulus);
    value = target;
    for (std::uint64_t i = 0; i <= (modulus - 1) / step; ++i) {
        const auto offset = i * step;
        const auto found = baby.find(value);
        if (found != baby.end() && found->second <= modulus - 1 - offset) {
            return offset + found->second;
        }
        value = mul_mod(value, jump, modulus);
    }
    return std::nullopt;
}
}  // namespace cp
