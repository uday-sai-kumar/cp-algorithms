#include <functional>
#include <iostream>
#include <utility>

template<class Function>
auto count_calls(Function function) {
    return [function = std::move(function), calls = 0](auto&&... args) mutable
            -> decltype(auto) {
        ++calls;
        std::cout << "call " << calls << '\n';
        return std::invoke(function, std::forward<decltype(args)>(args)...);
    };
}

int main() {
    auto scale = count_calls([](int value, int factor) { return value * factor; });
    const int first = scale(3, 4);
    const int second = scale(2, 5);
    std::cout << "results " << first << ' ' << second << '\n';
}
