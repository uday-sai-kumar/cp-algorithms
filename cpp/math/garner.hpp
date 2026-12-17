#pragma once

#include "congruences.hpp"

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {
// Reconstruct the least nonnegative CRT representative modulo output_modulus.
inline std::uint64_t garner_mod(const std::vector<Congruence>& equations,
                                 std::uint64_t output_modulus) {
    if (output_modulus == 0) throw std::invalid_argument("zero output modulus");
    std::vector<std::uint64_t> digits;
    digits.reserve(equations.size());
    for (const auto& equation : equations) {
        const auto modulus = equation.modulus;
        if (modulus <= 1) throw std::invalid_argument("input moduli must exceed one");
        std::uint64_t current = 0, weight = 1;
        for (std::size_t i = 0; i < digits.size(); ++i) {
            current = math_detail::add_reduced(current, mul_mod(weight, digits[i], modulus),
                                                modulus);
            weight = mul_mod(weight, equations[i].modulus, modulus);
        }
        const auto inverse = mod_inverse(weight, modulus);
        if (!inverse) throw std::invalid_argument("input moduli must be pairwise coprime");
        const auto delta = math_detail::subtract_reduced(equation.residue % modulus,
                                                          current, modulus);
        digits.push_back(mul_mod(delta, *inverse, modulus));
    }
    std::uint64_t answer = 0;
    for (auto count = digits.size(); count > 0; --count) {
        const auto i = count - 1;
        answer = math_detail::add_reduced(mul_mod(answer, equations[i].modulus, output_modulus),
                                          digits[i] % output_modulus, output_modulus);
    }
    return answer;
}
}  // namespace cp
