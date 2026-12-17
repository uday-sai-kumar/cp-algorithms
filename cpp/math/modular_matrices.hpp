#pragma once

#include "modular_power.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {
using ModMatrix = std::vector<std::vector<std::uint64_t>>;

namespace math_detail {
inline std::size_t columns(const ModMatrix& matrix) {
    if (matrix.empty() || matrix.front().empty()) {
        throw std::invalid_argument("matrix must have positive dimensions");
    }
    const auto width = matrix.front().size();
    if (std::ranges::any_of(matrix, [width](const auto& row) { return row.size() != width; })) {
        throw std::invalid_argument("ragged matrix");
    }
    return width;
}
}  // namespace math_detail

inline ModMatrix matrix_multiply_mod(const ModMatrix& left, const ModMatrix& right,
                                      std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    const auto width = math_detail::columns(right);
    if (math_detail::columns(left) != right.size()) {
        throw std::invalid_argument("incompatible dimensions");
    }
    ModMatrix result(left.size(), std::vector<std::uint64_t>(width));
    for (std::size_t row = 0; row < left.size(); ++row) {
        for (std::size_t inner = 0; inner < right.size(); ++inner) {
            if (left[row][inner] == 0) continue;
            for (std::size_t col = 0; col < width; ++col) {
                const auto product = mul_mod(left[row][inner], right[inner][col], modulus);
                auto& entry = result[row][col];
                entry = math_detail::add_reduced(entry, product, modulus);
            }
        }
    }
    return result;
}

// docs:begin matrix-power-iterative
inline ModMatrix matrix_power_mod(ModMatrix base, std::uint64_t exponent,
                                   std::uint64_t modulus) {
    if (modulus == 0 || math_detail::columns(base) != base.size()) {
        throw std::invalid_argument("need positive modulus and square matrix");
    }
    ModMatrix result(base.size(), std::vector<std::uint64_t>(base.size()));
    for (std::size_t i = 0; i < base.size(); ++i) result[i][i] = 1 % modulus;
    while (exponent != 0) {
        if (exponent & 1) result = matrix_multiply_mod(result, base, modulus);
        exponent >>= 1;
        if (exponent != 0) base = matrix_multiply_mod(base, base, modulus);
    }
    return result;
}
// docs:end matrix-power-iterative

// docs:begin matrix-power-recursive
inline ModMatrix matrix_power_mod_recursive(const ModMatrix& base, std::uint64_t exponent,
                                             std::uint64_t modulus) {
    if (modulus == 0 || math_detail::columns(base) != base.size()) {
        throw std::invalid_argument("need positive modulus and square matrix");
    }
    auto power = [&](auto&& self, std::uint64_t e) -> ModMatrix {
        if (e == 0) {
            ModMatrix identity(base.size(), std::vector<std::uint64_t>(base.size()));
            for (std::size_t i = 0; i < base.size(); ++i) identity[i][i] = 1 % modulus;
            return identity;
        }
        const auto half = self(self, e / 2);
        auto square = matrix_multiply_mod(half, half, modulus);
        if (e & 1) return matrix_multiply_mod(square, base, modulus);
        return square;
    };
    return power(power, exponent);
}
// docs:end matrix-power-recursive

}  // namespace cp
