#include <charconv>
#include <iostream>
#include <sstream>
#include <string>
#include <system_error>

int main() {
    std::istringstream input("3 4\n5\n");
    std::string token;
    int total = 0;
    int count = 0;
    while (input >> token) {
        int value = 0;
        const auto [next, error] = std::from_chars(token.data(), token.data() + token.size(), value);
        if (error != std::errc{} || next != token.data() + token.size()) {
            std::cerr << "Invalid integer: " << token << '\n';
            return 1;
        }
        total += value;
        ++count;
    }
    if (!input.eof() || input.bad()) {
        std::cerr << "Could not read integer data\n";
        return 1;
    }

    std::ostringstream output;
    output << "count=" << count << "\nsum=" << total << '\n';
    std::cout << output.str();
}
