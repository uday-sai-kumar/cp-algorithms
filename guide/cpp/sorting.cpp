#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

struct Result {
    int score;
    std::string name;
};

int main() {
    std::vector<Result> entries{{7, "maya"}, {5, "ana"}, {7, "dev"}};
    std::ranges::stable_sort(entries, {}, &Result::score);
    auto first = std::ranges::lower_bound(entries, 7, {}, &Result::score);
    std::cout << first->name << '\n';

    for (const auto& [score, name] : entries) {
        std::cout << name << ' ' << score << '\n';
    }
}
