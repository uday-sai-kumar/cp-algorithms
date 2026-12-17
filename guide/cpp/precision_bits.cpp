#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>

int main() {
    constexpr std::uint64_t wide = std::uint64_t{1} << 40;
    constexpr unsigned mask = 0b10110U;
    constexpr auto added = mask | (1U << 0);
    constexpr auto cleared = mask & ~(1U << 2);
    const bool close = std::abs((0.1 + 0.2) - 0.3) < 1e-12;

    std::cout << "wide " << wide << '\n'
              << "masks " << added << ' ' << cleared << '\n'
              << "set bits " << std::popcount(mask) << '\n'
              << "near " << (close ? "true" : "false") << '\n';
}
