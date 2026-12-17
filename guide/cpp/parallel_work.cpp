#include <future>
#include <iostream>

int sum_squares(int begin, int end) {
    int sum = 0;
    for (int i = begin; i < end; ++i) {
        sum += i * i;
    }
    return sum;
}

int main() {
    auto worker = std::async(std::launch::async, sum_squares, 1, 5);
    const int other = sum_squares(5, 9);
    std::cout << "sum of squares=" << worker.get() + other << '\n';
}
