#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

std::array<std::uint8_t, 6> encode(std::uint32_t id, std::uint16_t count) {
    return {
        static_cast<std::uint8_t>(id >> 24),
        static_cast<std::uint8_t>(id >> 16),
        static_cast<std::uint8_t>(id >> 8),
        static_cast<std::uint8_t>(id),
        static_cast<std::uint8_t>(count >> 8),
        static_cast<std::uint8_t>(count),
    };
}

int main() {
    const auto record = encode(0x12345678, 42);
    for (std::uint8_t byte : record) {
        std::cout << std::hex << std::setfill('0') << std::setw(2) << +byte;
    }
    std::cout << '\n';
}
