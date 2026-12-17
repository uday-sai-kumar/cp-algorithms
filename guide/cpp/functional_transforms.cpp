#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <ranges>
#include <vector>
#include <version>

int main() {
    const std::array raw{1, 2, 3, 5};
    const auto shift = [extra = 3](int x) { return x + extra; };
    auto mapped = raw | std::views::filter([](int x) { return x % 2 == 0 || x == 5; })
                      | std::views::transform(shift);
    std::vector<int> result;
    for (int x : mapped) result.push_back(x);
    std::cout << "mapped=" << result.at(0) << ',' << result.at(1) << '\n';
    std::cout << "sum=" << std::accumulate(result.begin(), result.end(), 0) << '\n';
    const std::array rest{5, 3};
    const auto subtract = [](int a, int b) { return a - b; };
#if defined(__cpp_lib_ranges_fold) && __cpp_lib_ranges_fold >= 202207L
    const auto folded = std::ranges::fold_left(rest, 20, subtract);
#else
    const auto folded = std::accumulate(rest.begin(), rest.end(), 20, subtract);
#endif
    std::cout << "fold=" << folded << '\n';
}
