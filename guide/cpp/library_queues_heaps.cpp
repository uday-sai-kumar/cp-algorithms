#include <functional>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <tuple>
#include <vector>

int main() {
    std::stack<int> lifo;
    std::queue<int> fifo;
    for (int value : {4, 9}) {
        lifo.push(value);
        fifo.push(value);
    }
    using Task = std::tuple<int, int, std::string>;
    std::priority_queue<Task, std::vector<Task>, std::greater<Task>> jobs;
    jobs.emplace(2, 0, "station");
    jobs.emplace(1, 1, "mall");
    jobs.emplace(1, 2, "shop");
    std::cout << "last_in=" << lifo.top() << '\n';
    std::cout << "first_in=" << fifo.front() << '\n';
    std::cout << "priority_order=";
    bool first = true;
    while (!jobs.empty()) {
        if (!first) std::cout << ',';
        std::cout << std::get<2>(jobs.top());
        first = false;
        jobs.pop();
    }
    std::cout << '\n';
}
