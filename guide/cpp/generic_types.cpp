#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

template<class T, std::size_t Capacity>
class Batch {
public:
    explicit Batch(std::array<T, Capacity> values)
        : values_(std::move(values)) {}

    const T& at(std::size_t index) const { return values_.at(index); }

    constexpr std::size_t size() const { return Capacity; }

private:
    std::array<T, Capacity> values_;
};

int main() {
    const Batch readings{std::array{5, 8, 13}};
    const Batch names{std::array{std::string("Mina"), std::string("Hana")}};
    std::cout << readings.size() << ' ' << readings.at(1) << '\n'
              << names.size() << ' ' << names.at(1) << '\n';
}
