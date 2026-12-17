#include <bit>
#include <iostream>
#include <numeric>

int main() {
    const unsigned mask = 0b10110;
    std::cout << "set bits=" << std::popcount(mask) << '\n';
    std::cout << "lcm=" << std::lcm(12, 18) << '\n';
}
