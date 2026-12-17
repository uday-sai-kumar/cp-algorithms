#include <charconv>
#include <iostream>
#include <string_view>
#include <system_error>

int main() {
    constexpr std::string_view token = "-19";
    int parsed{};
    const char* end = token.data() + token.size();
    const auto result = std::from_chars(token.data(), end, parsed);
    if (result.ec != std::errc{} || result.ptr != end) {
        std::cerr << "expected a complete integer token\n";
        return 1;
    }

    const double measurement = -3.75;
    const int truncated = static_cast<int>(measurement);
    const auto message = std::string_view{"score"};
    std::cout << message << ' ' << parsed << '\n'
              << "truncated " << truncated << '\n'
              << "letters " << message.size() << '\n';
}
