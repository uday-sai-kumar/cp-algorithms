#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
namespace math_detail {
inline std::string_view decimal_digits(std::string_view input) {
    if (input.empty() || std::ranges::any_of(input, [](char c) {
            return c < '0' || c > '9';
        })) {
        throw std::invalid_argument("expected a nonempty unsigned decimal string");
    }
    while (input.size() > 1 && input.front() == '0') input.remove_prefix(1);
    return input;
}
}  // namespace math_detail

inline std::string decimal_add(std::string_view a, std::string_view b) {
    a = math_detail::decimal_digits(a);
    b = math_detail::decimal_digits(b);
    std::string result;
    auto i = a.size(), j = b.size();
    unsigned carry = 0;
    while (i != 0 || j != 0 || carry != 0) {
        if (i != 0) carry += static_cast<unsigned>(a[--i] - '0');
        if (j != 0) carry += static_cast<unsigned>(b[--j] - '0');
        result.push_back(static_cast<char>('0' + carry % 10));
        carry /= 10;
    }
    std::ranges::reverse(result);
    return result;
}

inline std::string decimal_multiply(std::string_view a, std::string_view b) {
    a = math_detail::decimal_digits(a);
    b = math_detail::decimal_digits(b);
    if (a == "0" || b == "0") return "0";
    if (a.size() > std::numeric_limits<std::size_t>::max() - b.size()) {
        throw std::length_error("decimal result size overflow");
    }
    std::vector<unsigned> digits(a.size() + b.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        const auto x = static_cast<unsigned>(a[a.size() - 1 - i] - '0');
        unsigned carry = 0;
        for (std::size_t j = 0; j < b.size(); ++j) {
            const auto y = static_cast<unsigned>(b[b.size() - 1 - j] - '0');
            const auto updated = digits[i + j] + x * y + carry;
            digits[i + j] = updated % 10;
            carry = updated / 10;
        }
        digits[i + b.size()] = carry;
    }
    if (digits.back() == 0) digits.pop_back();
    std::string result;
    result.reserve(digits.size());
    for (auto it = digits.rbegin(); it != digits.rend(); ++it) {
        result.push_back(static_cast<char>('0' + *it));
    }
    return result;
}

inline std::pair<std::string, std::uint32_t> decimal_divide_small(
    std::string_view value, std::uint32_t divisor) {
    value = math_detail::decimal_digits(value);
    if (divisor == 0) throw std::invalid_argument("zero divisor");
    std::string quotient;
    std::uint64_t remainder = 0;
    for (const auto digit : value) {
        remainder = 10 * remainder + static_cast<unsigned>(digit - '0');
        const auto next = remainder / divisor;
        if (next != 0 || !quotient.empty()) quotient.push_back(static_cast<char>('0' + next));
        remainder %= divisor;
    }
    return {quotient.empty() ? "0" : quotient, static_cast<std::uint32_t>(remainder)};
}
}  // namespace cp
