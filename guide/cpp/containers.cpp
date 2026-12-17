#include <array>
#include <deque>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
    const std::array words{"red", "blue", "red", "green"};
    std::unordered_map<std::string, int> counts;
    std::unordered_set<std::string> distinct;
    for (const char* word : words) {
        ++counts[word];
        distinct.insert(word);
    }
    std::deque<int> work{6, 9};
    work.push_front(3);
    int first = work.front();
    work.pop_front();

    std::priority_queue<int, std::vector<int>, std::greater<>> smallest;
    for (int value : work) smallest.push(value);
    std::cout << counts.at("red") << ' ' << distinct.size() << '\n';
    std::cout << first << ' ' << smallest.top() << '\n';
}
