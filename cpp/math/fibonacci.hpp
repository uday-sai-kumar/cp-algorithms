#pragma once

#include "modular_power.hpp"

#include <bit>
#include <cstdint>
#include <stdexcept>
#include <utility>

namespace cp {
namespace math_detail {
inline std::pair<std::uint64_t, std::uint64_t> fibonacci_double(
    std::uint64_t a, std::uint64_t b, std::uint64_t modulus) {
    const auto twice_b = add_reduced(b, b, modulus);
    const auto doubled = mul_mod(a, subtract_reduced(twice_b, a, modulus), modulus);
    const auto following = add_reduced(mul_mod(a, a, modulus),
                                        mul_mod(b, b, modulus), modulus);
    return {doubled, following};
}
}  // namespace math_detail

// docs:begin fibonacci-doubling-recursive
inline std::uint64_t fibonacci_mod(std::uint64_t n, std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    using Pair = std::pair<std::uint64_t, std::uint64_t>;
    auto solve = [&](auto&& self, std::uint64_t index) -> Pair {
        if (index == 0) return {0, 1 % modulus};
        const auto [a, b] = self(self, index / 2);
        const auto [even, next] = math_detail::fibonacci_double(a, b, modulus);
        if (index & 1) return {next, math_detail::add_reduced(even, next, modulus)};
        return {even, next};
    };
    return solve(solve, n).first;
}
// docs:end fibonacci-doubling-recursive

// docs:begin fibonacci-doubling-iterative
inline std::uint64_t fibonacci_mod_iterative(std::uint64_t n, std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    std::uint64_t a = 0, b = 1 % modulus;
    for (auto bit = std::bit_width(n); bit > 0; --bit) {
        const auto [even, next] = math_detail::fibonacci_double(a, b, modulus);
        if ((n >> (bit - 1)) & 1) {
            a = next;
            b = math_detail::add_reduced(even, next, modulus);
        } else {
            a = even;
            b = next;
        }
    }
    return a;
}
// docs:end fibonacci-doubling-iterative
}  // namespace cp
