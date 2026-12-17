#include <chrono>
#include <iomanip>
#include <iostream>

int main() {
    using namespace std::chrono;
    const year_month_day start = year{2024} / February / 28;
    const year_month_day result{sys_days{start} + days{2}};

    std::cout << static_cast<int>(result.year()) << '-'
              << std::setfill('0') << std::setw(2) << static_cast<unsigned>(result.month()) << '-'
              << std::setw(2) << static_cast<unsigned>(result.day()) << '\n';
}
