#include <iostream>

int main() {
    constexpr int a = -7, b = 3;
    const int quotient = a / b;
    const int remainder = a % b;
    const bool adjust = remainder != 0 && ((remainder < 0) != (b < 0));
    const int floor_quotient = quotient - static_cast<int>(adjust);
    const int floor_remainder = adjust ? remainder + b : remainder;

    const int denominator = 0;
    const bool safe_check = denominator != 0 && 12 / denominator > 2;
    std::cout << "trunc " << quotient << ' ' << remainder << '\n'
              << "floor " << floor_quotient << ' ' << floor_remainder << '\n'
              << "precedence " << 2 + 3 * 4 << '\n'
              << "guard " << (safe_check ? "true" : "false") << '\n';
}
