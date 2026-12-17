#pragma once

#include "divisors.hpp"

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
inline std::vector<std::uint64_t> continued_fraction(std::uint64_t numerator,
                                                       std::uint64_t denominator) {
    if (denominator == 0) throw std::invalid_argument("zero denominator");
    std::vector<std::uint64_t> terms;
    while (denominator != 0) {
        terms.push_back(numerator / denominator);
        const auto remainder = numerator % denominator;
        numerator = denominator;
        denominator = remainder;
    }
    return terms;
}

inline std::vector<std::pair<std::uint64_t, std::uint64_t>> convergents(
    const std::vector<std::uint64_t>& terms) {
    if (terms.empty()) throw std::invalid_argument("empty continued fraction");
    std::vector<std::pair<std::uint64_t, std::uint64_t>> result;
    std::uint64_t p2 = 0, p1 = 1, q2 = 1, q1 = 0;
    for (std::size_t i = 0; i < terms.size(); ++i) {
        const auto term = terms[i];
        if (i != 0 && term == 0) throw std::invalid_argument("noninitial terms must be positive");
        const auto p = math_detail::checked_sum(math_detail::checked_product(term, p1), p2);
        const auto q = math_detail::checked_sum(math_detail::checked_product(term, q1), q2);
        result.emplace_back(p, q);
        p2 = p1;
        p1 = p;
        q2 = q1;
        q1 = q;
    }
    return result;
}
}  // namespace cp
