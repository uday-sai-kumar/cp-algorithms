#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int cases;
    if (!(std::cin >> cases)) return 0;
    for (int test = 0; test < cases; ++test) {
        int count;
        std::cin >> count;
        std::int64_t total = 0;
        for (int i = 0; i < count; ++i) {
            std::int64_t value;
            std::cin >> value;
            total += value;
        }
        std::cout << total << '\n';
    }
}
