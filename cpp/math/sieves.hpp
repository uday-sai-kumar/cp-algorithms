#pragma once

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {
inline std::vector<bool> prime_sieve(std::size_t limit) {
    if (limit == std::numeric_limits<std::size_t>::max()) {
        throw std::length_error("sieve size overflow");
    }
    std::vector<bool> prime(limit + 1, true);
    prime[0] = false;
    if (limit != 0) prime[1] = false;
    for (std::size_t p = 2; p <= limit / p; ++p) {
        if (!prime[p]) continue;
        for (auto composite = p * p; ; composite += p) {
            prime[composite] = false;
            if (limit - composite < p) break;
        }
    }
    return prime;
}

// Return the smallest prime factor of each integer from 2 through limit.
inline std::vector<std::size_t> smallest_prime_factors(std::size_t limit) {
    if (limit == std::numeric_limits<std::size_t>::max()) {
        throw std::length_error("sieve size overflow");
    }
    std::vector<std::size_t> factor(limit + 1), primes;
    for (std::size_t i = 2; i <= limit; ++i) {
        if (factor[i] == 0) {
            factor[i] = i;
            primes.push_back(i);
        }
        for (const auto p : primes) {
            if (p > factor[i] || p > limit / i) break;
            factor[i * p] = p;
        }
    }
    return factor;
}
}  // namespace cp
