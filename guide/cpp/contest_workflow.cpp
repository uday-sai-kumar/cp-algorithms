#include <array>
#include <iostream>

int main() {
    const std::array<long long, 5> values{10, 2, -1, 4, -2};
    std::array<long long, values.size() + 1> prefix{};
    for (std::size_t i = 0; i < values.size(); ++i) {
        prefix[i + 1] = prefix[i] + values[i];
    }
    constexpr std::size_t left = 1, right = 4;
    std::cout << prefix[right] - prefix[left] << '\n';
}
