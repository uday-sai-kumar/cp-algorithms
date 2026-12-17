#pragma once

#include "euclid.hpp"
#include "modular_power.hpp"

#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>

namespace cp {
// Work with the Bezout coefficient modulo modulus to avoid signed overflow.
inline std::optional<std::uint64_t> mod_inverse(std::uint64_t value,
                                                 std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    auto r = modulus;
    auto next_r = value % modulus;
    std::uint64_t coef = 0, next_coef = 1 % modulus;
    while (next_r != 0) {
        const auto quotient = r / next_r;
        const auto remainder = r % next_r;
        const auto product = mul_mod(quotient, next_coef, modulus);
        const auto updated = math_detail::subtract_reduced(coef, product, modulus);
        r = next_r;
        next_r = remainder;
        coef = next_coef;
        next_coef = updated;
    }
    return r == 1 ? std::optional{coef} : std::nullopt;
}

struct Congruence {
    std::uint64_t residue;
    std::uint64_t modulus;
    bool operator==(const Congruence&) const = default;
};

// The result represents every solution as residue + k*modulus.
inline std::optional<Congruence> linear_congruence(std::uint64_t a,
                                                   std::uint64_t b,
                                                   std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    const auto gcd = gcd_euclid(a, modulus);
    if (b % gcd != 0) return std::nullopt;
    const auto reduced = modulus / gcd;
    const auto inverse = *mod_inverse(a / gcd, reduced);
    return Congruence{mul_mod(b / gcd, inverse, reduced), reduced};
}

// Generalized CRT, including intersecting noncoprime moduli.
inline std::optional<Congruence> crt_pair(Congruence a, Congruence b) {
    if (a.modulus == 0 || b.modulus == 0) {
        throw std::invalid_argument("zero modulus");
    }
    a.residue %= a.modulus;
    b.residue %= b.modulus;
    const auto gcd = gcd_euclid(a.modulus, b.modulus);
    const auto delta = math_detail::subtract_reduced(
        b.residue, a.residue % b.modulus, b.modulus);
    if (delta % gcd != 0) return std::nullopt;
    const auto reduced = b.modulus / gcd;
    if (a.modulus > std::numeric_limits<std::uint64_t>::max() / reduced) {
        throw std::overflow_error("CRT modulus does not fit uint64_t");
    }
    const auto inverse = *mod_inverse(a.modulus / gcd, reduced);
    const auto step = mul_mod(delta / gcd, inverse, reduced);
    return Congruence{a.residue + a.modulus * step, a.modulus * reduced};
}
}  // namespace cp
