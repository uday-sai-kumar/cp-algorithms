#include <iostream>
#include <mutex>
#include <thread>

int main() {
    std::mutex lock;
    int total = 0;
    const auto deposit = [&] {
        for (int i = 0; i < 51; ++i) {
            std::lock_guard guard(lock);
            ++total;
        }
    };
    {
        std::jthread first(deposit);
        std::jthread second(deposit);
    }  // Both workers join before the result is read.
    std::cout << "total=" << total << '\n';
}
