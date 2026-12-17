#pragma once

#include <array>
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace cp {
// Repeated odd-base power queries modulo 2^bits, bits in [3,64].
class FactoredPowerOfTwo {
public:
    explicit FactoredPowerOfTwo(unsigned bits) : bits_(bits) {
        if (bits < 3 || bits > 64) throw std::invalid_argument("expected 3 through 64 bits");
        mask_ = bits == 64 ? std::numeric_limits<std::uint64_t>::max()
                           : (std::uint64_t{1} << bits) - 1;
        std::uint64_t inverse_five = 1;
        for (unsigned precision = 1; precision < 64; precision *= 2) {
            inverse_five *= 2 - 5 * inverse_five;
        }
        std::array<std::uint64_t, 64> inverse_powers{};
        inverse_powers[2] = inverse_five;
        for (unsigned k = 3; k < bits_; ++k) {
            inverse_powers[k] = inverse_powers[k - 1] * inverse_powers[k - 1];
        }
        // Lift one low bit at a time to compute 4*log_5(1 + 2^k).
        for (unsigned k = 2; k < bits_; ++k) {
            auto unit = 1 + (std::uint64_t{1} << k);
            for (unsigned j = 2; j < bits_; ++j) {
                const auto bit = std::uint64_t{1} << j;
                if ((unit & bit) != 0) {
                    unit *= inverse_powers[j];
                    logarithm_[k] |= bit;
                }
            }
        }
    }

    std::uint64_t power(std::uint64_t scalar, std::uint64_t base,
                         std::uint64_t exponent) const {
        if ((base & 1) == 0) throw std::invalid_argument("base must be odd");
        if ((base & 2) != 0) {
            base = std::uint64_t{0} - base;
            if ((exponent & 1) != 0) scalar = std::uint64_t{0} - scalar;
        }
        // Unsigned wraparound preserves all low bits of the power-of-two ring.
        std::uint64_t log = 0;
        for (unsigned k = 2; k < bits_; ++k) {
            if (((base >> k) & 1) != 0) {
                base += base << k;
                log -= logarithm_[k];
            }
        }
        auto target = log * exponent;
        for (unsigned k = 2; k < bits_; ++k) {
            if (((target >> k) & 1) != 0) {
                scalar += scalar << k;
                target -= logarithm_[k];
            }
        }
        return scalar & mask_;
    }

private:
    unsigned bits_;
    std::uint64_t mask_ = 0;
    std::array<std::uint64_t, 64> logarithm_{};
};
}  // namespace cp
