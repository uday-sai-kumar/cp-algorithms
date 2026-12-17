#include <array>
#include <iostream>
#include <string_view>

std::string_view result_name(int code) {
    switch (code) {
    case 200:
    case 204:
        return "success";
    case 404:
        return "missing";
    default:
        return "other";
    }
}

int main() {
    constexpr std::array codes{200, 404, 500, 204};
    for (const int code : codes) {
        std::cout << code << ' ' << result_name(code) << '\n';
    }

    int sum = 0;
    for (int i = 1; i < 8; ++i) {
        if (i % 2 == 0) continue;
        sum += i;
        if (sum >= 9) break;
    }
    std::cout << "odd sum " << sum << '\n';
}
