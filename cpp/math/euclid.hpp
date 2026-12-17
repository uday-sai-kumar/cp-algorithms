#pragma once

#include <cstdint>
#include <limits>
#include <stdexcept>

namespace cp {
// docs:begin gcd-iterative
inline std::uint64_t gcd_euclid(std::uint64_t a, std::uint64_t b) {
    while (b != 0) {
        const auto remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}
// docs:end gcd-iterative

// docs:begin gcd-recursive
inline std::uint64_t gcd_recursive(std::uint64_t a, std::uint64_t b) {
    return b == 0 ? a : gcd_recursive(b, a % b);
}
// docs:end gcd-recursive

inline std::uint64_t lcm_checked(std::uint64_t a, std::uint64_t b) {
    if (a == 0 || b == 0) return 0;
    const auto factor = a / gcd_euclid(a, b);
    if (factor > std::numeric_limits<std::uint64_t>::max() / b) {
        throw std::overflow_error("lcm does not fit uint64_t");
    }
    return factor * b;
}

struct Bezout {
    std::int64_t gcd;
    std::int64_t x;
    std::int64_t y;
};

// docs:begin extended-gcd-iterative
inline Bezout extended_gcd(std::int64_t a, std::int64_t b) {
    constexpr auto minimum = std::numeric_limits<std::int64_t>::min();
    if (a == minimum || b == minimum) {
        throw std::invalid_argument("extended_gcd excludes INT64_MIN");
    }
    auto r = a < 0 ? -a : a;
    auto next_r = b < 0 ? -b : b;
    std::int64_t x = 1, next_x = 0, y = 0, next_y = 1;
    while (next_r != 0) {
        const auto quotient = r / next_r;
        const auto remainder = r % next_r;
        const auto x_remainder = x - quotient * next_x;
        const auto y_remainder = y - quotient * next_y;
        r = next_r;
        next_r = remainder;
        x = next_x;
        next_x = x_remainder;
        y = next_y;
        next_y = y_remainder;
    }
    return {r, a < 0 ? -x : x, b < 0 ? -y : y};
}
// docs:end extended-gcd-iterative

// docs:begin extended-gcd-recursive
inline Bezout extended_gcd_recursive(std::int64_t a, std::int64_t b) {
    constexpr auto minimum = std::numeric_limits<std::int64_t>::min();
    if (a == minimum || b == minimum) {
        throw std::invalid_argument("extended_gcd excludes INT64_MIN");
    }
    auto solve = [](auto&& self, std::int64_t r, std::int64_t s) -> Bezout {
        if (s == 0) return {r, 1, 0};
        const auto [gcd, x, y] = self(self, s, r % s);
        return {gcd, y, x - (r / s) * y};
    };
    auto [gcd, x, y] = solve(solve, a < 0 ? -a : a, b < 0 ? -b : b);
    return {gcd, a < 0 ? -x : x, b < 0 ? -y : y};
}
// docs:end extended-gcd-recursive

}  // namespace cp
