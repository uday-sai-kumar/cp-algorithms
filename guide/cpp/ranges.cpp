#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <ranges>

int main() {
    const std::array values{3, 1, 4, 1, 5};
    auto squares = values
        | std::views::filter([](int value) { return value % 2 == 1; })
        | std::views::transform([](int value) { return value * value; });

    for (int square : squares) std::cout << square << '\n';

    std::array<int, values.size() + 1> prefix{};
    std::partial_sum(values.begin(), values.end(), prefix.begin() + 1);
    // Sum of the half-open interval [1, 4).
    std::cout << prefix[4] - prefix[1] << '\n';
}
