#include <iostream>
#include <string_view>

constexpr std::string_view mode() {
    if consteval {
        return "compile";
    } else {
        return "runtime";
    }
}

int main() {
    constexpr auto built = mode();
    static_assert(built == "compile");
    std::cout << "mode=" << built << '\n';
    std::cout << "mode=" << mode() << '\n';
}
