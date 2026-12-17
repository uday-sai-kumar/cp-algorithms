#include <array>
#include <functional>
#include <iostream>
#include <iterator>
#include <numeric>
#include <ranges>
#include <string_view>
#include <version>

int main() {
    const std::array records{'a', 'a', 'b', 'a', 'a'};
    std::cout << "runs=";
    bool first = true;
    const auto emit = [&first](auto size) {
        if (!first) std::cout << ',';
        std::cout << size;
        first = false;
    };
#if defined(__cpp_lib_ranges_chunk_by) && __cpp_lib_ranges_chunk_by >= 202202L
    for (const auto run : records | std::views::chunk_by(std::ranges::equal_to{})) {
        emit(std::ranges::distance(run));
    }
#else
    for (std::size_t start = 0; start < records.size();) {
        auto end = start + 1;
        while (end < records.size() && records[end] == records[start]) ++end;
        emit(end - start);
        start = end;
    }
#endif
    const std::array values{2, 3, 4};
    std::array<int, 3> prefix{};
    std::partial_sum(values.begin(), values.end(), prefix.begin());
    std::cout << "\nprefix=" << prefix[0] << ',' << prefix[1] << ',' << prefix[2] << '\n';
    std::cout << "pairs=";
    first = true;
    const std::string_view letters = "abc";
    for (std::size_t i = 0; i < letters.size(); ++i) {
        for (std::size_t j = i + 1; j < letters.size(); ++j) {
            if (!first) std::cout << ',';
            std::cout << letters[i] << letters[j];
            first = false;
        }
    }
    std::cout << '\n';
}
