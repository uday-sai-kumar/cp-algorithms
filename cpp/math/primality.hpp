#pragma once

#include "modular_power.hpp"

#include <array>
#include <bit>
#include <cstdint>

namespace cp {
// Deterministic Miller-Rabin for all unsigned 64-bit inputs.
inline bool is_prime_u64(std::uint64_t n) {
    if (n < 2) return false;
    if ((n & 1) == 0) return n == 2;
    const auto twos = std::countr_zero(n - 1);
    const auto odd = (n - 1) >> twos;
    constexpr std::array<std::uint64_t, 7> bases{
        2, 325, 9375, 28178, 450775, 9780504, 1795265022
    };
    for (const auto base : bases) {
        if (base % n == 0) continue;
        auto value = pow_mod(base, odd, n);
        if (value == 1 || value == n - 1) continue;
        for (int i = 1; i < twos && value != n - 1; ++i) {
            value = mul_mod(value, value, n);
        }
        if (value != n - 1) return false;
    }
    return true;
}
}  // namespace cp
