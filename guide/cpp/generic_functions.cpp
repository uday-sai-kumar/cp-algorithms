#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

template<class T>
std::vector<T> repeat_value(const T& value, std::size_t count) {
    return std::vector<T>(count, value);
}

int main() {
    const auto counts = repeat_value(7, 3);
    const auto labels = repeat_value(std::string{"go"}, 2);
    std::cout << counts.size() << " x " << counts.front() << '\n'
              << labels.size() << " x " << labels.front() << '\n';
}
