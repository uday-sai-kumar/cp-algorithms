#include <iostream>
#include <list>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>

int main() {
    using Entry = std::pair<std::string, int>;
    using Entries = std::list<Entry>;
    Entries values{{"alpha", 1}, {"beta", 2}, {"gamma", 3}};
    std::unordered_map<std::string, Entries::iterator> index;
    for (auto it = values.begin(); it != values.end(); ++it) index.emplace(it->first, it);
    values.splice(values.end(), values, index.at("alpha"));
    values.splice(values.begin(), values, index.at("gamma"));
    const auto removed = values.back();
    index.erase(removed.first);
    values.pop_back();
    const Entries reverse_order(values.rbegin(), values.rend());
    const std::map<std::string, int> by_key(values.begin(), values.end());
    const std::map<std::string, int> reversed_by_key(reverse_order.begin(), reverse_order.end());
    std::cout << "removed=" << removed.first << ':' << removed.second << '\n';
    std::cout << "remaining=" << values.front().first << ',' << values.back().first << '\n';
    std::cout << "same_order=" << (values == reverse_order ? "yes" : "no") << '\n';
    std::cout << "same_mapping=" << (by_key == reversed_by_key ? "yes" : "no") << '\n';
}
