#pragma once

#include <cstdint>
#include <limits>
#include <stdexcept>

namespace cp {
namespace math_detail {
inline std::uint64_t add_reduced(std::uint64_t a, std::uint64_t b,
                                  std::uint64_t modulus) {
    return a >= modulus - b ? a - (modulus - b) : a + b;
}

inline std::uint64_t subtract_reduced(std::uint64_t a, std::uint64_t b,
                                       std::uint64_t modulus) {
    return a >= b ? a - b : modulus - (b - a);
}
}  // namespace math_detail

// Computes a*b mod modulus across the full unsigned 64-bit range.
inline std::uint64_t mul_mod(std::uint64_t a, std::uint64_t b,
                              std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    a %= modulus;
    b %= modulus;
    if (b != 0 && a <= std::numeric_limits<std::uint64_t>::max() / b) {
        return a * b % modulus;
    }
    std::uint64_t result = 0;
    while (b != 0) {
        if (b & 1) result = math_detail::add_reduced(result, a, modulus);
        a = math_detail::add_reduced(a, a, modulus);
        b >>= 1;
    }
    return result;
}

// docs:begin modular-power-iterative
inline std::uint64_t pow_mod(std::uint64_t base, std::uint64_t exponent,
                              std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    std::uint64_t answer = 1 % modulus;
    while (exponent != 0) {
        if (exponent & 1) answer = mul_mod(answer, base, modulus);
        exponent >>= 1;
        if (exponent != 0) base = mul_mod(base, base, modulus);
    }
    return answer;
}
// docs:end modular-power-iterative

// docs:begin modular-power-recursive
inline std::uint64_t pow_mod_recursive(std::uint64_t base,
                                        std::uint64_t exponent,
                                        std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    if (exponent == 0) return 1 % modulus;
    const auto half = pow_mod_recursive(base, exponent / 2, modulus);
    const auto square = mul_mod(half, half, modulus);
    return exponent & 1 ? mul_mod(square, base, modulus) : square;
}
// docs:end modular-power-recursive

}  // namespace cp
