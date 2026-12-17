#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

struct Record {
    int score;
    std::string_view name;
};

int main() {
    std::array data{Record{7, "oak"}, Record{3, "pear"},
                    Record{7, "ash"}, Record{9, "plum"}};
    std::ranges::stable_sort(data, {}, &Record::score);
    std::cout << "order=";
    bool first = true;
    for (const auto& item : data) {
        if (!first) std::cout << ',';
        std::cout << item.name;
        first = false;
    }
    const auto equal = std::ranges::equal_range(data, 7, {}, &Record::score);
    std::cout << "\nlower_7=" << equal.begin() - data.begin() << '\n';
    std::cout << "upper_7=" << equal.end() - data.begin() << '\n';
    const bool found = std::ranges::binary_search(data, 8, {}, &Record::score);
    std::cout << "found_8=" << (found ? "yes" : "no") << '\n';
}
