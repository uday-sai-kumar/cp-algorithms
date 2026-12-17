#include "structures/main_lorentz.hpp"
#include "structures/sqrt_tree.hpp"
#include "structures/suffix_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

void check_sqrt_tree() {
    std::mt19937 random(6);
    for (std::size_t size = 1; size < 200; ++size) {
        std::vector<std::string> values;
        for (std::size_t i = 0; i < size; ++i) values.push_back(std::to_string(i % 10));
        const cp::SqrtTree tree(values, std::plus<>{});
        for (std::size_t left = 0; left < size; ++left) {
            const auto right = left + 1 + random() % (size - left);
            const auto expected = std::accumulate(values.begin() + left, values.begin() + right,
                                                  std::string{});
            assert(tree.query(left, right) == expected);
        }
    }
}

void check_suffix_tree() {
    std::mt19937 random(9);
    std::vector<std::string> texts{"", std::string(1000, 'a'), "banana", std::string("\0\xff\0\xff", 4)};
    std::string alphabet;
    for (int byte = 0; byte < 256; ++byte) alphabet.push_back(static_cast<char>(byte));
    texts.push_back(alphabet);
    for (int trial = 0; trial < 480; ++trial) {
        std::string text(random() % 50, '\0');
        for (auto& c : text) c = static_cast<char>(random() % 7);
        texts.push_back(text);
    }
    for (const auto& text : texts) {
        const cp::UkkonenSuffixTree tree(text);
        const std::string_view view(text);
        std::vector<std::size_t> order(text.size());
        std::iota(order.begin(), order.end(), std::size_t{0});
        std::sort(order.begin(), order.end(), [&](auto a, auto b) {
            return view.substr(a) < view.substr(b);
        });
        assert(tree.suffix_order() == order);
        assert(tree.suffix_order_recursive() == order);
        assert(tree.contains(""));
        for (int trial = 0; trial < 20; ++trial) {
            std::string pattern(random() % 6, '\0');
            for (auto& c : pattern) c = static_cast<char>(random() % 7);
            assert(tree.contains(pattern) == view.contains(pattern));
            if (!view.empty()) {
                const auto left = random() % view.size();
                const auto count = random() % (1 + view.size() - left);
                assert(tree.contains(view.substr(left, count)));
            }
        }
    }
}


void check_repetitions() {
    std::vector<std::string> texts;
    for (std::size_t n = 0; n <= 10; ++n) {
        for (std::size_t mask = 0; mask < (std::size_t{1} << n); ++mask) {
            std::string text(n, '\0');
            for (std::size_t i = 0; i < n; ++i) {
                if ((mask >> i) & 1) text[i] = static_cast<char>(255);
            }
            texts.push_back(text);
        }
    }
    std::mt19937 random(13);
    for (int trial = 0; trial < 160; ++trial) {
        std::string text(random() % 60, '#');
        for (auto& c : text) c = static_cast<char>((random() % 3) * 35);
        texts.push_back(text);
    }
    for (const auto& text : texts) {
        const std::string_view view(text);
        std::vector<std::pair<std::size_t, std::size_t>> expected, actual;
        for (std::size_t begin = 0; begin < text.size(); ++begin) {
            for (std::size_t period = 1; period <= (text.size() - begin) / 2; ++period) {
                if (view.substr(begin, period) == view.substr(begin + period, period)) {
                    expected.emplace_back(begin, period);
                }
            }
        }
        const auto groups = cp::tandem_repetition_groups(text);
        const auto iterative = cp::tandem_repetition_groups_iterative(text);
        assert(std::ranges::equal(groups, iterative, [](auto a, auto b) {
            return a.first == b.first && a.last == b.last && a.period == b.period;
        }));
        for (auto [first, last, period] : groups) {
            for (auto start = first; start < last; ++start) actual.emplace_back(start, period);
        }
        std::sort(actual.begin(), actual.end());
        assert(actual == expected);
    }
}

}  // namespace

int main() {
    check_sqrt_tree();
    check_suffix_tree();
    check_repetitions();
    std::cout << "Advanced structures passed.\n";
}
