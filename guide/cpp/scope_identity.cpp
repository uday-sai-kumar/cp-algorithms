#include <iostream>
#include <vector>

auto make_counter() {
    return [count = 0]() mutable {
        ++count;
        return count;
    };
}

int main() {
    std::vector<int> values{3};
    auto& alias = values;
    auto separate = values;
    std::cout << "same value " << (values == separate ? "true" : "false") << '\n'
              << "same object " << (&alias == &values ? "true" : "false") << '\n';
    alias.front() = 8;
    std::cout << "after edit " << values.front() << ' ' << separate.front() << '\n';

    auto a = make_counter();
    auto b = make_counter();
    const int first = a();
    const int second = a();
    const int independent = b();
    std::cout << "counters " << first << ' ' << second << ' ' << independent << '\n';
}
