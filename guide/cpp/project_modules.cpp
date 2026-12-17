#include <iostream>
#include <span>

namespace report {
int total(std::span<const int> values) {
    int result = 0;
    for (int value : values) {
        result += value;
    }
    return result;
}
}

int main() {
    const int values[] = {3, 4, 5};
    std::cout << "total=" << report::total(values) << '\n';
}
