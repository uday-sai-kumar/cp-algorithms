#include <iostream>
#include <ranges>
#include <vector>
#include <version>

int main() {
    auto squares = std::views::iota(1, 10)
                 | std::views::filter([](int x) { return x % 2 == 0; })
                 | std::views::transform([](int x) { return x * x; })
                 | std::views::take(3);
    const auto first = squares.begin();
    std::cout << "first=" << *first << '\n';
    auto remainder = squares | std::views::drop(1);
#if defined(__cpp_lib_ranges_to_container) && __cpp_lib_ranges_to_container >= 202202L
    const auto stored = std::ranges::to<std::vector<int>>(remainder);
#else
    std::vector<int> stored;
    for (int value : remainder) stored.push_back(value);
#endif
    std::cout << "rest=" << stored.at(0) << ',' << stored.at(1) << '\n';
}
