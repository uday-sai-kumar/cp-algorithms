#pragma once

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace cp {

inline bool balanced_parentheses(std::string_view text) {
    std::size_t depth = 0;
    for (char c : text) {
        if (c == '(') {
            ++depth;
        } else if (c == ')' && depth > 0) {
            --depth;
        } else {
            return false;
        }
    }
    return depth == 0;
}

inline std::optional<std::string> next_balanced_parentheses(std::string_view text) {
    if (!balanced_parentheses(text)) throw std::invalid_argument("expected balanced parentheses");
    std::size_t available = 0;
    for (std::size_t i = text.size(); i > 0;) {
        --i;
        if (text[i] == ')') {
            ++available;
            continue;
        }
        // A balanced input guarantees at least one closing bracket to consume.
        if (--available == 0) continue;
        const auto remaining = text.size() - i - 1;
        const auto opens = (remaining - (available - 1)) / 2;
        std::string result(text.substr(0, i));
        result.push_back(')');
        result.append(opens, '(');
        result.append(remaining - opens, ')');
        return result;
    }
    return std::nullopt;
}

}  // namespace cp
