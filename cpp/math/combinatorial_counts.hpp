#pragma once

#include "divisors.hpp"
#include "euclid.hpp"
#include "primality.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {
inline std::uint64_t binomial(std::uint64_t n, std::uint64_t k) {
    if (k > n) return 0;
    k = std::min(k, n - k);
    std::uint64_t result = 1;
    for (std::uint64_t i = 1; i <= k; ++i) {
        const auto numerator = n - k + i;
        const auto common = gcd_euclid(numerator, i);
        result = math_detail::checked_product(result / (i / common),
                                               numerator / common);
    }
    return result;
}

inline std::uint64_t catalan(std::uint64_t n) {
    std::uint64_t result = 1;
    for (std::uint64_t i = 0; i < n; ++i) {
        // C_(i+1) = C_i * (4*i+2)/(i+2). The result overflows before i=37.
        const auto numerator = 4 * i + 2;
        const auto denominator = i + 2;
        const auto common = gcd_euclid(numerator, denominator);
        result = math_detail::checked_product(result / (denominator / common),
                                               numerator / common);
    }
    return result;
}

inline std::uint64_t factorial_prime_power(std::uint64_t n, std::uint64_t prime) {
    if (!is_prime_u64(prime)) throw std::invalid_argument("factor must be prime");
    std::uint64_t exponent = 0;
    while (n != 0) {
        n /= prime;
        exponent += n;
    }
    return exponent;
}

class PrimeBinomial {
public:
    PrimeBinomial(std::size_t limit, std::uint64_t prime) : prime_(prime) {
        if (!is_prime_u64(prime) || limit >= prime) {
            throw std::invalid_argument("need prime modulus and limit < modulus");
        }
        if (limit == std::numeric_limits<std::size_t>::max()) {
            throw std::length_error("factorial table size overflow");
        }
        factorial_.resize(limit + 1, 1);
        inverse_.resize(limit + 1);
        for (std::size_t i = 1; i <= limit; ++i) {
            factorial_[i] = mul_mod(factorial_[i - 1], i, prime_);
        }
        inverse_[limit] = pow_mod(factorial_[limit], prime_ - 2, prime_);
        for (auto i = limit; i > 0; --i) {
            inverse_[i - 1] = mul_mod(inverse_[i], i, prime_);
        }
    }

    std::uint64_t choose(std::size_t n, std::size_t k) const {
        if (n >= factorial_.size()) throw std::out_of_range("factorial table");
        if (k > n) return 0;
        return mul_mod(factorial_[n], mul_mod(inverse_[k], inverse_[n - k], prime_),
                       prime_);
    }

private:
    std::uint64_t prime_;
    std::vector<std::uint64_t> factorial_, inverse_;
};
}  // namespace cp
