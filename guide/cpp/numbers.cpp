#include <bit>
#include <cstdint>
#include <iostream>
#include <numeric>

std::int64_t positive_mod(std::int64_t value, std::int64_t modulus) {
    auto remainder = value % modulus;
    return remainder < 0 ? remainder + modulus : remainder;
}

int main() {
    std::int64_t n = 1'000'000'000;
    std::cout << n * n << '\n';
    std::cout << positive_mod(-13, 5) << '\n';
    std::uint32_t mask = 0b101101;
    std::cout << std::popcount(mask) << '\n';
    std::cout << std::gcd(42, 56) << '\n';
}
