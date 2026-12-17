#include <iostream>

int main() {
    constexpr int n = 100;
    int linear = 0;
    int quadratic = 0;
    for (int i = 0; i < n; ++i) {
        ++linear;
        for (int j = i + 1; j < n; ++j) {
            ++quadratic;
        }
    }
    std::cout << "linear=" << linear << "\nquadratic=" << quadratic << '\n';
}
