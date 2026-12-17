#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
namespace lyndon_detail {

inline unsigned symbol(std::string_view text, std::size_t index) {
    return static_cast<unsigned char>(text[index]);
}

// Return the endpoint of the scanned repetition and the primitive factor's length.
inline std::pair<std::size_t, std::size_t> scan(std::string_view text, std::size_t begin) {
    auto probe = begin + 1;
    auto compared = begin;
    while (probe < text.size() && symbol(text, compared) <= symbol(text, probe)) {
        if (symbol(text, compared) < symbol(text, probe)) compared = begin;
        else ++compared;
        ++probe;
    }
    return {compared, probe - compared};
}

}  // namespace lyndon_detail

// Returns the half-open spans of the nonincreasing Lyndon factors.
inline std::vector<std::pair<std::size_t, std::size_t>> lyndon_factors(std::string_view text) {
    std::vector<std::pair<std::size_t, std::size_t>> spans;
    for (std::size_t begin = 0; begin < text.size();) {
        const auto [compared, width] = lyndon_detail::scan(text, begin);
        while (begin <= compared) {
            spans.emplace_back(begin, begin + width);
            begin += width;
        }
    }
    return spans;
}

inline std::size_t minimum_rotation(std::string_view text) {
    std::string doubled;
    if (text.size() > doubled.max_size() / 2) throw std::length_error("text too large");
    doubled.reserve(2 * text.size());
    doubled.append(text);
    doubled.append(text);
    std::size_t best = 0;
    for (std::size_t begin = 0; begin < text.size();) {
        best = begin;
        const auto [compared, width] = lyndon_detail::scan(doubled, begin);
        do {
            begin += width;
        } while (begin <= compared);
    }
    return best;
}

}  // namespace cp
