#include <array>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

int main() {
    const std::string storage = "north|east|south";
    const std::string_view text(storage);
    const auto first = text.find('|');
    if (first == std::string_view::npos) throw std::runtime_error("missing separator");
    const auto second = text.find('|', first + 1);
    if (second == std::string_view::npos) throw std::runtime_error("missing separator");

    // C++ substr takes the start offset and a length.
    const auto middle = text.substr(first + 1, second - first - 1);
    const std::array fields{text.substr(0, first), middle, text.substr(second + 1)};
    std::string joined;
    for (std::size_t i = 0; i < fields.size(); ++i) {
        if (i > 0) joined.append(" / ");
        joined.append(fields[i]);
    }

    const auto south = text.find("south");
    const bool has_west = text.find("west") != std::string_view::npos;
    std::cout << "middle=" << middle << '\n'
              << "south_at=" << south << '\n'
              << "west_present=" << (has_west ? "yes" : "no") << '\n'
              << "joined=" << joined << '\n';
}
