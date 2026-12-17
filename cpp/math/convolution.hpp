#pragma once

#include "modular_power.hpp"

#include <bit>
#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numbers>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
inline constexpr std::uint64_t ntt_modulus = 998244353;

namespace math_detail {
template<class T>
void reverse_index_bits(std::vector<T>& values) {
    const auto n = values.size();
    std::size_t reversed = 0;
    for (std::size_t i = 1; i < n; ++i) {
        auto bit = n >> 1;
        while ((reversed & bit) != 0) {
            reversed ^= bit;
            bit >>= 1;
        }
        reversed ^= bit;
        if (i < reversed) std::swap(values[i], values[reversed]);
    }
}

// docs:begin fft-transform-iterative
inline void fft(std::vector<std::complex<double>>& values, bool inverse) {
    const auto n = values.size();
    if (n <= 1) return;
    if (!std::has_single_bit(n)) throw std::invalid_argument("FFT length must be a power of two");
    reverse_index_bits(values);
    for (std::size_t half = 1; half < n; half *= 2) {
        const auto angle = (inverse ? -1 : 1) * std::numbers::pi / static_cast<double>(half);
        const auto root = std::polar(1.0, angle);
        for (std::size_t block = 0; block < n; block += 2 * half) {
            std::complex<double> factor{1.0};
            for (std::size_t j = 0; j < half; ++j) {
                auto& a = values[block + j];
                auto& b = values[block + j + half];
                const auto other = factor * b;
                b = a - other;
                a += other;
                factor *= root;
            }
        }
    }
    if (inverse) {
        for (auto& value : values) value /= static_cast<double>(n);
    }
}

// docs:end fft-transform-iterative

// docs:begin fft-transform-recursive
inline void fft_recursive(std::vector<std::complex<double>>& values, bool inverse) {
    const auto n = values.size();
    if (n <= 1) return;
    if (!std::has_single_bit(n)) throw std::invalid_argument("FFT length must be a power of two");
    std::vector<std::complex<double>> work(n);
    auto transform = [&](auto&& self, std::size_t source, std::size_t stride,
                         std::size_t output, std::size_t width) -> void {
        if (width == 1) {
            work[output] = values[source];
            return;
        }
        const auto half = width / 2;
        self(self, source, stride * 2, output, half);
        self(self, source + stride, stride * 2, output + half, half);
        const auto angle = (inverse ? -1 : 1) * std::numbers::pi / static_cast<double>(half);
        const auto root = std::polar(1.0, angle);
        std::complex<double> factor{1.0};
        for (std::size_t j = 0; j < half; ++j) {
            auto& even = work[output + j];
            auto& odd = work[output + j + half];
            const auto other = factor * odd;
            odd = even - other;
            even += other;
            factor *= root;
        }
    };
    transform(transform, 0, 1, 0, n);
    if (inverse) {
        for (auto& value : work) value /= static_cast<double>(n);
    }
    values.swap(work);
}
// docs:end fft-transform-recursive

inline void ntt(std::vector<std::uint64_t>& values, bool inverse) {
    constexpr auto modulus = ntt_modulus;
    const auto n = values.size();
    reverse_index_bits(values);
    for (std::size_t half = 1; half < n; half *= 2) {
        const auto exponent = (modulus - 1) / (2 * half);
        const auto root = pow_mod(3, inverse ? modulus - 1 - exponent : exponent, modulus);
        for (std::size_t block = 0; block < n; block += 2 * half) {
            std::uint64_t factor = 1;
            for (std::size_t j = 0; j < half; ++j) {
                auto& a = values[block + j];
                auto& b = values[block + j + half];
                const auto other = factor * b % modulus;
                b = subtract_reduced(a, other, modulus);
                a = add_reduced(a, other, modulus);
                factor = factor * root % modulus;
            }
        }
    }
    if (inverse) {
        const auto scale = pow_mod(n, modulus - 2, modulus);
        for (auto& value : values) value = value * scale % modulus;
    }
}

inline std::size_t convolution_size(std::size_t a, std::size_t b, std::size_t limit) {
    if (a > limit || b - 1 > limit - a) {
        throw std::length_error("convolution transform too large");
    }
    return a + (b - 1);
}

using FFTKernel = void (*)(std::vector<std::complex<double>>&, bool);

inline std::vector<double> convolution_fft_with(const std::vector<double>& a,
                                                const std::vector<double>& b,
                                                FFTKernel transform) {
    if (a.empty() || b.empty()) return {};
    constexpr auto max_power = std::bit_floor(std::numeric_limits<std::size_t>::max());
    const auto count = convolution_size(a.size(), b.size(), max_power);
    const auto size = std::bit_ceil(count);
    std::vector<std::complex<double>> left(size), right(size);
    for (std::size_t i = 0; i < a.size(); ++i) left[i] = a[i];
    for (std::size_t i = 0; i < b.size(); ++i) right[i] = b[i];
    transform(left, false);
    transform(right, false);
    for (std::size_t i = 0; i < size; ++i) left[i] *= right[i];
    transform(left, true);
    std::vector<double> result(count);
    for (std::size_t i = 0; i < count; ++i) result[i] = std::real(left[i]);
    return result;
}

}  // namespace math_detail

inline std::vector<double> convolution_fft(const std::vector<double>& a,
                                            const std::vector<double>& b) {
    return math_detail::convolution_fft_with(a, b, math_detail::fft);
}

inline std::vector<double> convolution_fft_recursive(const std::vector<double>& a,
                                                      const std::vector<double>& b) {
    return math_detail::convolution_fft_with(a, b, math_detail::fft_recursive);
}

inline std::vector<std::uint64_t> convolution_ntt(const std::vector<std::uint64_t>& a,
                                                   const std::vector<std::uint64_t>& b) {
    if (a.empty() || b.empty()) return {};
    constexpr auto modulus = ntt_modulus;
    const auto count = math_detail::convolution_size(a.size(), b.size(), 1U << 23);
    const auto size = std::bit_ceil(count);
    std::vector<std::uint64_t> left(size), right(size);
    for (std::size_t i = 0; i < a.size(); ++i) left[i] = a[i] % modulus;
    for (std::size_t i = 0; i < b.size(); ++i) right[i] = b[i] % modulus;
    math_detail::ntt(left, false);
    math_detail::ntt(right, false);
    for (std::size_t i = 0; i < size; ++i) left[i] = left[i] * right[i] % modulus;
    math_detail::ntt(left, true);
    left.resize(count);
    return left;
}
}  // namespace cp
