#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct Result {
    std::string name;
    int score;
};

template<class Item, class Key>
std::vector<Item> stable_rank(std::vector<Item> records, Key score) {
    std::ranges::stable_sort(records, std::ranges::greater{}, score);
    return records;
}

int main() {
    const std::vector<Result> results{{"Iris", 9}, {"Pavel", 6}, {"Mina", 9}};
    const auto ranked = stable_rank(results, &Result::score);
    for (const auto& result : ranked) {
        std::cout << result.name << ' ' << result.score << '\n';
    }
}
