#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>

template<std::size_t N>
constexpr auto squares() {
    static_assert(N <= 65'536);
    std::array<std::uint32_t, N> table{};
    for (std::size_t i = 0; i < N; ++i) {
        const auto value = static_cast<std::uint32_t>(i);
        table[i] = value * value;
    }
    return table;
}

consteval unsigned one_based(unsigned index) { return index + 1; }

int main() {
    constexpr auto table = squares<6>();
    constexpr auto position = one_based(3);
    static_assert(table[position] == 16);
    std::size_t query = 5;
    std::cout << "table[4]=" << table[position] << '\n'
              << "table[5]=" << table.at(query) << '\n';
}
