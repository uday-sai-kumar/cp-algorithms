#include <concepts>
#include <iostream>
#include <string>

template<class T>
concept Labelled = requires(const T& item) {
    { item.label() } -> std::same_as<std::string>;
};

struct Parcel {
    std::string label() const { return "parcel"; }
};

struct Invoice {
    int number;
    std::string label() const { return "invoice " + std::to_string(number); }
};

std::string describe(const Labelled auto& item) {
    return "[" + item.label() + "]";
}

int main() {
    static_assert(Labelled<Parcel> && Labelled<Invoice>);
    static_assert(!Labelled<int>);
    std::cout << describe(Parcel{}) << '\n' << describe(Invoice{8}) << '\n';
}
