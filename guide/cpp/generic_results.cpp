#include <iostream>
#include <optional>
#include <string_view>
#include <variant>
#include <version>

#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202202L
#include <expected>
#endif

enum class ParseError { invalid_score };

std::optional<int> lookup(std::string_view key) {
    if (key == "blue") return 0;
    return std::nullopt;
}

using ParseResult = std::variant<int, ParseError>;

ParseResult parse_score(std::string_view text) {
    if (text.empty() || text.size() > 3) return ParseError::invalid_score;
    int score = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') return ParseError::invalid_score;
        score = score * 10 + (ch - '0');
    }
    if (score > 100) return ParseError::invalid_score;
    return score;
}

#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202202L
std::expected<int, ParseError> parse_score_expected(std::string_view text) {
    const auto result = parse_score(text);
    if (const int* score = std::get_if<int>(&result)) return *score;
    return std::unexpected(std::get<ParseError>(result));
}
#endif

void print_score(std::string_view text) {
#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202202L
    const auto score = parse_score_expected(text);
#else
    const auto result = parse_score(text);
    const auto* score = std::get_if<int>(&result);
#endif
    if (score) std::cout << "score=" << *score << '\n';
    else std::cout << "invalid score\n";
}

int main() {
    std::cout << "blue=" << lookup("blue").value_or(-1) << '\n'
              << "red=" << lookup("red").value_or(-1) << '\n';
    print_score("42");
    print_score("101");
}
