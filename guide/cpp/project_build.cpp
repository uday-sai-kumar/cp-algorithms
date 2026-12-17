#include <iostream>

constexpr int triangular(int n) {
    return n * (n + 1) / 2;
}

static_assert(triangular(0) == 0);
static_assert(triangular(5) == 15);

int main() {
    std::cout << "triangular=" << triangular(5) << '\n';
}
