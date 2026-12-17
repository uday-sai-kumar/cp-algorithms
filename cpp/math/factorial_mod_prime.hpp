#pragma once

#include "primality.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {
class PrimeFactorial {
public:
    explicit PrimeFactorial(std::uint64_t prime) : prime_(prime) {
        if (!is_prime_u64(prime)) throw std::invalid_argument("modulus must be prime");
        if (prime > std::numeric_limits<std::size_t>::max()) {
            throw std::length_error("factorial table size overflow");
        }
        factorial_.resize(static_cast<std::size_t>(prime), 1);
        for (std::size_t i = 1; i < factorial_.size(); ++i) {
            factorial_[i] = mul_mod(factorial_[i - 1], i, prime_);
        }
    }

    // The residue of n! after removing every factor equal to prime_.
    std::uint64_t unit(std::uint64_t n) const {
        std::uint64_t result = 1;
        while (n != 0) {
            const auto blocks = n / prime_;
            result = mul_mod(result, factorial_[static_cast<std::size_t>(n % prime_)], prime_);
            if (blocks & 1) result = prime_ - result;
            n = blocks;
        }
        return result;
    }

    std::uint64_t exponent(std::uint64_t n) const {
        std::uint64_t result = 0;
        while (n != 0) {
            n /= prime_;
            result += n;
        }
        return result;
    }

private:
    std::uint64_t prime_;
    std::vector<std::uint64_t> factorial_;
};
}  // namespace cp
