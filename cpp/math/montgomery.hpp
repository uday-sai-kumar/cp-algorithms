#pragma once

#include <cstdint>
#include <stdexcept>

namespace cp {
// Montgomery products for an odd modulus in (1, 2^31).
class Montgomery32 {
public:
    explicit Montgomery32(std::uint32_t modulus) : modulus_(modulus) {
        if (modulus_ <= 1 || modulus_ >= (std::uint64_t{1} << 31) ||
            (modulus_ & 1) == 0) {
            throw std::invalid_argument("need an odd modulus between 1 and 2^31");
        }
        std::uint32_t inverse = 1;
        for (unsigned bits = 1; bits < 32; bits <<= 1) {
            const auto product = static_cast<std::uint32_t>(std::uint64_t{modulus_} * inverse);
            const auto correction = static_cast<std::uint32_t>(std::uint64_t{2} - product);
            inverse = static_cast<std::uint32_t>(std::uint64_t{inverse} * correction);
        }
        negative_inverse_ = static_cast<std::uint32_t>(std::uint64_t{0} - inverse);
    }

    std::uint32_t encode(std::uint64_t value) const {
        constexpr auto radix = std::uint64_t{1} << 32;
        return static_cast<std::uint32_t>((value % modulus_) * (radix % modulus_) % modulus_);
    }

    std::uint32_t decode(std::uint32_t value) const {
        check(value);
        return reduce(value);
    }

    std::uint32_t multiply(std::uint32_t a, std::uint32_t b) const {
        check(a);
        check(b);
        return reduce(std::uint64_t{a} * b);
    }

private:
    void check(std::uint32_t value) const {
        if (value >= modulus_) throw std::invalid_argument("unreduced Montgomery residue");
    }

    std::uint32_t reduce(std::uint64_t value) const {
        const auto low = static_cast<std::uint32_t>(value);
        const auto multiplier = static_cast<std::uint32_t>(std::uint64_t{low} * negative_inverse_);
        const auto quotient = (value + std::uint64_t{multiplier} * modulus_) >> 32;
        return static_cast<std::uint32_t>(quotient >= modulus_ ? quotient - modulus_ : quotient);
    }

    std::uint32_t modulus_, negative_inverse_;
};
}  // namespace cp
