#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace cp {
namespace expression_detail {

using Integer = std::int64_t;
constexpr auto minimum = std::numeric_limits<Integer>::min();
constexpr auto maximum = std::numeric_limits<Integer>::max();

inline int precedence(char op) {
    if (op == 'p' || op == 'n') return 3;
    if (op == '*' || op == '/') return 2;
    return 1;
}

inline Integer binary(Integer a, Integer b, char op) {
    switch (op) {
    case '+':
        if ((b > 0 && a > maximum - b) || (b < 0 && a < minimum - b)) {
            throw std::overflow_error("addition overflow");
        }
        return a + b;
    case '-':
        if ((b > 0 && a < minimum + b) || (b < 0 && a > maximum + b)) {
            throw std::overflow_error("subtraction overflow");
        }
        return a - b;
    case '*':
        if ((a > 0 && (b > maximum / a || b < minimum / a))
            || (a < 0 && b > 0 && a < minimum / b)
            || (a < 0 && b < 0 && a < maximum / b)) {
            throw std::overflow_error("multiplication overflow");
        }
        return a * b;
    case '/':
        if (b == 0) throw std::domain_error("division by zero");
        if (a == minimum && b == -1) throw std::overflow_error("division overflow");
        return a / b;
    default:
        throw std::invalid_argument("invalid operator");
    }
}

inline void apply(std::vector<Integer>& values, char op) {
    if (op == 'p' || op == 'n') {
        if (values.empty()) throw std::invalid_argument("missing unary operand");
        if (op == 'n') values.back() = binary(0, values.back(), '-');
        return;
    }
    if (values.size() < 2) throw std::invalid_argument("missing binary operand");
    const auto right = values.back();
    values.pop_back();
    values.back() = binary(values.back(), right, op);
}

inline bool digit(char c) { return '0' <= c && c <= '9'; }

}  // namespace expression_detail

inline std::int64_t evaluate_expression(std::string_view text) {
    using namespace expression_detail;
    std::vector<Integer> values;
    std::vector<char> operators;

    const auto reduce = [&] {
        const auto op = operators.back();
        operators.pop_back();
        apply(values, op);
    };

    bool need_operand = true;
    for (std::size_t i = 0; i < text.size();) {
        const char c = text[i];
        if (std::string_view(" \t\n\r\f\v").find(c) != std::string_view::npos) {
            ++i;
            continue;
        }
        if (need_operand && digit(c)) {
            Integer literal = 0;
            do {
                const Integer value = text[i++] - '0';
                if (literal > (maximum - value) / 10) throw std::overflow_error("literal overflow");
                literal = literal * 10 + value;
            } while (i < text.size() && digit(text[i]));
            values.push_back(literal);
            need_operand = false;
            continue;
        }
        ++i;
        if (need_operand && c == '(') {
            operators.push_back(c);
        } else if (need_operand && (c == '+' || c == '-')) {
            operators.push_back(c == '+' ? 'p' : 'n');
        } else if (!need_operand && c == ')') {
            while (!operators.empty() && operators.back() != '(') reduce();
            if (operators.empty()) throw std::invalid_argument("unmatched closing parenthesis");
            operators.pop_back();
        } else if (!need_operand && (c == '+' || c == '-' || c == '*' || c == '/')) {
            while (!operators.empty() && operators.back() != '('
                   && precedence(operators.back()) >= precedence(c)) {
                reduce();
            }
            operators.push_back(c);
            need_operand = true;
        } else {
            throw std::invalid_argument("unexpected expression token");
        }
    }
    if (need_operand) throw std::invalid_argument("missing operand");
    while (!operators.empty()) {
        if (operators.back() == '(') throw std::invalid_argument("unmatched opening parenthesis");
        reduce();
    }
    return values.back();
}

}  // namespace cp
