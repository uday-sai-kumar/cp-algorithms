#include <array>
#include <iostream>
#include <stdexcept>
#include <utility>

int clamp_to(int value, int low, int high) {
    if (low > high) {
        throw std::invalid_argument("interval is reversed");
    }
    return value < low ? low : value > high ? high : value;
}

int main() {
    const std::array cases{
        std::pair{-1, 0}, std::pair{0, 0}, std::pair{5, 5}, std::pair{11, 10}
    };
    for (auto [input, expected] : cases) {
        if (clamp_to(input, 0, 10) != expected) {
            std::cerr << "failed for input " << input << '\n';
            return 1;
        }
    }
    try {
        clamp_to(2, 3, 1);
    } catch (const std::invalid_argument&) {
        std::cout << "passed=5\n";
        return 0;
    }
    std::cerr << "reversed interval was accepted\n";
    return 1;
}
