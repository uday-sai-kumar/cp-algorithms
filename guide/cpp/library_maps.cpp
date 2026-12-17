#include <iostream>
#include <map>
#include <string>
#include <unordered_map>

int main() {
    std::unordered_map<std::string, int> counts{{"beta", 2}, {"alpha", 5}};
    counts.try_emplace("alpha", 99);
    counts.insert_or_assign("gamma", 7);
    const auto missing = counts.find("delta");
    std::cout << "found=" << counts.at("alpha") << '\n';
    std::cout << "missing=" << (missing == counts.end() ? -1 : missing->second) << '\n';
    std::cout << "size=" << counts.size() << '\n';
    const std::map<std::string, int> sorted(counts.begin(), counts.end());
    std::cout << "keys=";
    for (const auto& [key, value] : sorted) {
        if (key != sorted.begin()->first) std::cout << ',';
        std::cout << key;
    }
    std::cout << '\n';
}
