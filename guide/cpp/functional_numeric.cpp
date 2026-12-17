#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <numeric>
#include <random>
#include <vector>

int main() {
    std::array values{8, 2, 6, 4};
    std::ranges::sort(values);
    const auto mean = std::accumulate(values.begin(), values.end(), 0.0) / values.size();
    const auto median = std::midpoint(static_cast<double>(values[1]),
                                      static_cast<double>(values[2]));
    std::mt19937 engine(42);
    std::vector<int> sample;
    std::sample(values.begin(), values.end(), std::back_inserter(sample), 3, engine);
    std::uniform_int_distribution<int> die(1, 6);
    const int draw = die(engine);
    std::cout << "gcd=" << std::gcd(12, 18) << '\n';
    std::cout << "lcm=" << std::lcm(12, 18) << '\n';
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "mean=" << mean << '\n';
    std::cout << "median=" << median << '\n';
    std::cout << "sample_size=" << sample.size() << '\n';
    std::cout << "in_range=" << (1 <= draw && draw <= 6 ? "yes" : "no") << '\n';
}
