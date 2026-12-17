#pragma once

#include "discrete_log.hpp"
#include "divisors.hpp"
#include "primality.hpp"

#include <cstdint>
#include <optional>
#include <stdexcept>

namespace cp {
inline std::uint64_t primitive_root_prime(std::uint64_t prime) {
    if (!is_prime_u64(prime)) throw std::invalid_argument("modulus must be prime");
    if (prime == 2) return 1;
    const auto factors = factor_trial(prime - 1);
    for (std::uint64_t candidate = 2; candidate < prime; ++candidate) {
        bool generates = true;
        for (const auto& [factor, exponent] : factors) {
            if (pow_mod(candidate, (prime - 1) / factor, prime) == 1) {
                generates = false;
                break;
            }
        }
        if (generates) return candidate;
    }
    throw std::logic_error("prime field must have a generator");
}

// Return one root of x^exponent = value modulo prime, if one exists.
inline std::optional<std::uint64_t> discrete_root_prime(
    std::uint64_t exponent, std::uint64_t value, std::uint64_t prime) {
    if (exponent == 0 || !is_prime_u64(prime)) {
        throw std::invalid_argument("need positive exponent and prime modulus");
    }
    if (value % prime == 0) return 0;
    const auto generator = primitive_root_prime(prime);
    const auto logarithm = discrete_log_coprime(generator, value, prime);
    if (!logarithm) return std::nullopt;
    const auto solution = linear_congruence(exponent, *logarithm, prime - 1);
    if (!solution) return std::nullopt;
    return pow_mod(generator, solution->residue, prime);
}
}  // namespace cp
