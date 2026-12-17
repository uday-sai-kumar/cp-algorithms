#pragma once

#include "modular_power.hpp"

#include <cstdint>
#include <stdexcept>
#include <utility>

namespace cp {
namespace math_detail {
inline std::pair<std::uint64_t, std::uint64_t> fibonacci_pair(
    std::uint64_t n, std::uint64_t modulus) {
    if (n == 0) return {0, 1 % modulus};
    const auto [a, b] = fibonacci_pair(n / 2, modulus);
    const auto twice_b = add_reduced(b, b, modulus);
    const auto doubled = mul_mod(a, subtract_reduced(twice_b, a, modulus), modulus);
    const auto following = add_reduced(mul_mod(a, a, modulus),
                                        mul_mod(b, b, modulus), modulus);
    if (n & 1) return {following, add_reduced(doubled, following, modulus)};
    return {doubled, following};
}
}  // namespace math_detail

inline std::uint64_t fibonacci_mod(std::uint64_t n, std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    return math_detail::fibonacci_pair(n, modulus).first;
}
}  // namespace cp
