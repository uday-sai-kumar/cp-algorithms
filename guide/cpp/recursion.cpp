#include <array>
#include <iostream>
#include <span>

// docs:begin sum-iterative
int sum_iterative(std::span<const int> values) {
    int total = 0;
    for (int value : values) total += value;
    return total;
}
// docs:end sum-iterative

// docs:begin sum-recursive
int sum_divide_and_conquer(std::span<const int> values) {
    if (values.empty()) return 0;
    if (values.size() == 1) return values.front();
    auto middle = values.size() / 2;
    return sum_divide_and_conquer(values.first(middle))
         + sum_divide_and_conquer(values.subspan(middle));
}
// docs:end sum-recursive

int main() {
    const std::array values{4, -3, 7, 1};
    std::cout << sum_iterative(values) << '\n';
    std::cout << sum_divide_and_conquer(values) << '\n';
}
