#pragma once

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
namespace math_detail {
inline std::uint64_t checked_product(std::uint64_t a, std::uint64_t b) {
    if (b != 0 && a > std::numeric_limits<std::uint64_t>::max() / b) {
        throw std::overflow_error("product does not fit uint64_t");
    }
    return a * b;
}

inline std::uint64_t checked_sum(std::uint64_t a, std::uint64_t b) {
    if (a > std::numeric_limits<std::uint64_t>::max() - b) {
        throw std::overflow_error("sum does not fit uint64_t");
    }
    return a + b;
}
}  // namespace math_detail

inline std::vector<std::pair<std::uint64_t, unsigned>> factor_trial(std::uint64_t n) {
    if (n == 0) throw std::invalid_argument("zero has no finite factorization");
    std::vector<std::pair<std::uint64_t, unsigned>> factors;
    for (std::uint64_t p = 2; p <= n / p; p += p == 2 ? 1 : 2) {
        if (n % p != 0) continue;
        unsigned exponent = 0;
        do {
            n /= p;
            ++exponent;
        } while (n % p == 0);
        factors.emplace_back(p, exponent);
    }
    if (n > 1) factors.emplace_back(n, 1);
    return factors;
}

inline std::uint64_t totient(std::uint64_t n) {
    auto result = n;
    for (const auto& [prime, exponent] : factor_trial(n)) {
        result -= result / prime;
    }
    return result;
}

inline std::uint64_t divisor_count(std::uint64_t n) {
    std::uint64_t count = 1;
    for (const auto& [prime, exponent] : factor_trial(n)) count *= exponent + 1;
    return count;
}

inline std::uint64_t divisor_sum(std::uint64_t n) {
    std::uint64_t result = 1;
    for (const auto& [prime, exponent] : factor_trial(n)) {
        std::uint64_t power = 1, subtotal = 1;
        for (unsigned i = 0; i < exponent; ++i) {
            power *= prime;  // Each power divides the original input.
            subtotal = math_detail::checked_sum(subtotal, power);
        }
        result = math_detail::checked_product(result, subtotal);
    }
    return result;
}
}  // namespace cp
