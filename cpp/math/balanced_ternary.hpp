#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>

namespace cp {
// 'T' represents -1, and '0' and '1' retain their usual values.
inline std::string to_balanced_ternary(std::int64_t value) {
    if (value == 0) return "0";
    std::string digits;
    while (value != 0) {
        auto digit = value % 3;
        value /= 3;
        if (digit == 2) {
            digit = -1;
            ++value;
        } else if (digit == -2) {
            digit = 1;
            --value;
        }
        digits.push_back(digit < 0 ? 'T' : static_cast<char>('0' + digit));
    }
    std::ranges::reverse(digits);
    return digits;
}

inline std::int64_t from_balanced_ternary(std::string_view digits) {
    if (digits.empty()) throw std::invalid_argument("empty balanced ternary input");
    constexpr auto limit = std::numeric_limits<std::int64_t>::max();
    std::uint64_t magnitude = 0;
    bool negative = false;
    for (const auto ch : digits) {
        if (ch != 'T' && ch != '0' && ch != '1') throw std::invalid_argument("bad digit");
        auto digit = ch == 'T' ? -1 : ch - '0';
        if (magnitude == 0) negative = digit < 0;
        if (negative) digit = -digit;
        const auto cap = static_cast<std::uint64_t>(limit) + negative;
        const auto before_digit = digit < 0 ? cap + 1 : cap - static_cast<unsigned>(digit);
        if (magnitude > before_digit / 3) throw std::overflow_error("value exceeds int64_t");
        magnitude *= 3;
        if (digit < 0) --magnitude;
        else magnitude += static_cast<unsigned>(digit);
    }
    if (negative && magnitude > static_cast<std::uint64_t>(limit)) {
        return std::numeric_limits<std::int64_t>::min();
    }
    const auto result = static_cast<std::int64_t>(magnitude);
    return negative ? -result : result;
}
}  // namespace cp
