#include <algorithm>
#include <iostream>
#include <map>
#include <string_view>

int main() {
    std::map<char, int> counts;
    for (auto c : std::string_view("aba")) ++counts[c];
    for (auto c : std::string_view("bcc")) --counts[c];
    const auto found = counts.find('x');
    std::cout << "missing=" << (found == counts.end() ? 0 : found->second) << '\n';
    int total = 0;
    for (const auto& entry : counts) total += entry.second;
    std::cout << "signed_total=" << total << '\n';
    std::cout << "positive=";
    for (const auto& [key, count] : counts) {
        for (int slot = 0; slot < count; ++slot) std::cout << key;
    }
    std::cout << '\n';
    std::cout << "zero_present=" << (counts.contains('b') ? "yes" : "no") << '\n';
    const std::map<char, int> first{{'a', 2}, {'b', 2}}, second{{'a', 3}, {'c', 1}};
    std::cout << "intersection_a=" << std::min(first.at('a'), second.at('a')) << '\n';
}
