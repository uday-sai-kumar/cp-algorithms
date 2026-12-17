#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <vector>

std::size_t brute_pairs(const std::vector<int>& values, int target) {
    std::size_t pairs = 0;
    for (std::size_t i = 0; i < values.size(); ++i) {
        for (std::size_t j = i + 1; j < values.size(); ++j) {
            if (std::int64_t{values[i]} + values[j] == target) ++pairs;
        }
    }
    return pairs;
}

std::size_t fast_pairs(const std::vector<int>& values, int target) {
    std::unordered_map<std::int64_t, std::size_t> seen;
    std::size_t pairs = 0;
    for (auto value : values) {
        const auto prior = seen.find(std::int64_t{target} - value);
        if (prior != seen.end()) pairs += prior->second;
        ++seen[value];
    }
    return pairs;
}

void check(const std::vector<int>& values, int target) {
    const auto expected = brute_pairs(values, target);
    const auto actual = fast_pairs(values, target);
    if (expected == actual) return;
    std::cerr << "target=" << target << " expected=" << expected << " actual=" << actual
              << " values=";
    for (auto value : values) std::cerr << ' ' << value;
    std::cerr << '\n';
    throw std::runtime_error("pair counts differ");
}

int main() {
    check({}, 0);
    check({1, 1, 1}, 2);
    check({-2, 0, 2, 2}, 0);

    std::uint32_t state = 42;
    auto sample = [&]() {
        // The cast reduces the generator state modulo 2^32.
        state = static_cast<std::uint32_t>(std::uint64_t{1664525} * state + 1013904223);
        return state >> 16;
    };
    constexpr int trials = 300;
    for (int trial = 0; trial < trials; ++trial) {
        std::vector<int> values(sample() % 16);
        for (auto& value : values) value = static_cast<int>(sample() % 11) - 5;
        const auto target = static_cast<int>(sample() % 21) - 10;
        check(values, target);
    }
    std::cout << "matched=" << trials + 3 << '\n';
}
