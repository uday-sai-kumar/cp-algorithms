#include <algorithm>
#include <iostream>
#include <vector>

std::vector<int> append_copy(std::vector<int> values, int value = 7) {
    values.push_back(value);
    return values;
}

void append_in_place(std::vector<int>& values, int value) {
    values.push_back(value);
}

int main() {
    std::vector<int> original{2, 5};
    const auto copied = append_copy(original);
    append_in_place(original, 11);

    const auto [low, high] = std::ranges::minmax(copied);
    std::cout << "original last " << original.back() << '\n'
              << "copy last " << copied.back() << '\n'
              << "copy bounds " << low << ' ' << high << '\n';
}
