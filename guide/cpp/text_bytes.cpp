#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string_view>

int main() {
    constexpr std::u8string_view text = u8"caf\u00E9";
    std::size_t code_points = 0;
    for (const char8_t unit : text) {
        // With a known-valid UTF-8 string, every non-continuation byte starts a code point.
        if ((static_cast<unsigned>(unit) & 0xC0U) != 0x80U) ++code_points;
    }

    std::cout << "code points " << code_points << '\n'
              << "UTF-8 bytes " << text.size() << '\n'
              << "hex" << std::hex << std::setfill('0');
    for (const char8_t unit : text) {
        std::cout << ' ' << std::setw(2) << static_cast<unsigned>(unit);
    }
    std::cout << '\n';
}
