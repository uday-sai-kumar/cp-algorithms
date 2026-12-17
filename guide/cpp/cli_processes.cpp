#include <charconv>
#include <iostream>
#include <string_view>
#include <system_error>

int main(int argc, char* argv[]) {
    int limit = 3;
    if (argc == 3 && std::string_view(argv[1]) == "--limit") {
        const std::string_view text(argv[2]);
        const auto [next, error] = std::from_chars(text.data(), text.data() + text.size(), limit);
        if (error != std::errc{} || next != text.data() + text.size() || limit < 0) {
            std::cerr << "--limit requires a nonnegative integer\n";
            return 2;
        }
    } else if (argc != 1) {
        std::cerr << "Usage: program [--limit N]\n";
        return 2;
    }
    std::cout << "limit=" << limit << '\n';
}
