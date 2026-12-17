#pragma once

#include "convolution.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {
// Invert a series modulo x^terms and the fixed NTT prime.
inline std::vector<std::uint64_t> power_series_inverse(
    const std::vector<std::uint64_t>& input, std::size_t terms) {
    constexpr auto p = ntt_modulus;
    if (terms == 0) return {};
    if (terms > (1U << 22)) throw std::length_error("power series transform too large");
    if (input.empty() || input[0] % p == 0) {
        throw std::invalid_argument("nonzero constant term required");
    }
    std::vector<std::uint64_t> inverse{pow_mod(input[0], p - 2, p)};
    while (inverse.size() < terms) {
        const auto length = std::min(terms, 2 * inverse.size());
        const auto prefix_size = std::min(length, input.size());
        std::vector<std::uint64_t> prefix(prefix_size);
        std::copy_n(input.begin(), prefix_size, prefix.begin());
        auto correction = convolution_ntt(prefix, inverse);
        correction.resize(length);
        for (auto& value : correction) {
            value = value == 0 ? 0 : p - value;
        }
        correction[0] = (correction[0] + 2) % p;
        inverse = convolution_ntt(inverse, correction);
        inverse.resize(length);
    }
    return inverse;
}
}  // namespace cp
