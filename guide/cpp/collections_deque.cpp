#include <algorithm>
#include <deque>
#include <iostream>
#include <string_view>

void print_queue(std::string_view label, const std::deque<int>& queue) {
    std::cout << label << '=';
    bool first = true;
    for (int value : queue) {
        if (!first) std::cout << ',';
        std::cout << value;
        first = false;
    }
    std::cout << '\n';
}

int main() {
    std::deque<int> queue{1, 2, 3};
    queue.push_back(4);
    queue.pop_front();
    print_queue("bounded", queue);
    for (int item : {7, 8}) {
        queue.push_front(item);
        queue.pop_back();
    }
    print_queue("left_batch", queue);
    std::rotate(queue.begin(), queue.begin() + 1, queue.end());
    print_queue("rotated", queue);
    std::cout << "pop_left=" << queue.front() << '\n';
    queue.pop_front();
    print_queue("remaining", queue);
}
