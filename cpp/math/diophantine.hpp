#pragma once

#include "euclid.hpp"

#include <cstdint>
#include <optional>

namespace cp {
struct DiophantineFamily {
    std::int64_t x, y, dx, dy;
    bool all_pairs;
};

// For a nondegenerate equation: (x + t*dx, y + t*dy), t in the integers.
inline std::optional<DiophantineFamily> solve_diophantine(
    std::int32_t a, std::int32_t b, std::int32_t c) {
    if (a == 0 && b == 0) {
        if (c == 0) return DiophantineFamily{0, 0, 0, 0, true};
        return std::nullopt;
    }
    const auto [g, x, y] = extended_gcd(a, b);
    if (c % g != 0) return std::nullopt;
    const auto scale = c / g;
    return DiophantineFamily{x * scale, y * scale, b / g, -(a / g), false};
}
}  // namespace cp
