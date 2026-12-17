#pragma once

#include <algorithm>
#include <cstddef>
#include <span>
#include <string_view>
#include <vector>

namespace cp {

struct RepetitionGroup {
    std::size_t first, last, period;
};

namespace repetition_detail {

inline std::vector<std::size_t> z(std::span<const unsigned> symbols) {
    std::vector<std::size_t> lengths(symbols.size());
    std::size_t start = 0, end = 0;
    for (std::size_t i = 1; i < symbols.size(); ++i) {
        auto matched = i < end ? std::min(end - i, lengths[i - start]) : 0;
        while (matched < symbols.size() - i && symbols[matched] == symbols[i + matched]) {
            ++matched;
        }
        lengths[i] = matched;
        if (i + matched > end) {
            start = i;
            end = i + matched;
        }
    }
    return lengths;
}

inline void crossing(std::span<const unsigned> left, std::span<const unsigned> right,
                     std::size_t offset, bool mirrored, std::vector<RepetitionGroup>& output) {
    const auto size = left.size() + right.size();
    const std::vector<unsigned> backwards(left.rbegin(), left.rend());
    const auto backward = z(backwards);

    std::vector<unsigned> joined(right.begin(), right.end());
    joined.push_back(256);  // Outside the byte alphabet.
    joined.insert(joined.end(), left.begin(), left.end());
    const auto forward = z(joined);

    for (std::size_t period = 1; period <= std::min(left.size(), size / 2); ++period) {
        // Compare the pair (anchor, first byte of right). Vary the repeat's
        // start within the backward and forward stretches of equal pairs.
        const auto anchor = left.size() - period;
        const auto before = period < backward.size() ? backward[period] : 0;
        const auto after = forward[right.size() + 1 + anchor];
        const auto maximum_shift = std::min(before, period - 1);
        const auto minimum_shift = std::max(period - std::min(period, after),
                                            mirrored ? std::size_t{1} : std::size_t{0});
        if (minimum_shift > maximum_shift) continue;

        const auto first = anchor - maximum_shift;
        const auto last = anchor - minimum_shift;  // Inclusive in this orientation.
        if (mirrored) {
            const auto limit = size - 2 * period;
            output.push_back({offset + (limit - last), offset + (limit - first) + 1, period});
        } else {
            output.push_back({offset + first, offset + last + 1, period});
        }
    }
}

inline void split_crossings(std::span<const unsigned> left, std::span<const unsigned> right,
                            std::size_t offset, std::vector<RepetitionGroup>& output) {
    crossing(left, right, offset, false, output);
    const std::vector<unsigned> reverse_right(right.rbegin(), right.rend());
    const std::vector<unsigned> reverse_left(left.rbegin(), left.rend());
    crossing(reverse_right, reverse_left, offset, true, output);
}

// docs:begin repetition-splits-recursive
inline void recurse(std::span<const unsigned> symbols, std::size_t offset,
                    std::vector<RepetitionGroup>& output) {
    if (symbols.size() < 2) return;
    const auto split = symbols.size() / 2;
    const auto left = symbols.first(split);
    const auto right = symbols.subspan(split);
    recurse(left, offset, output);
    recurse(right, offset + split, output);
    split_crossings(left, right, offset, output);
}
// docs:end repetition-splits-recursive

// docs:begin repetition-splits-iterative
inline void iterate(std::span<const unsigned> symbols, std::size_t offset,
                    std::vector<RepetitionGroup>& output) {
    struct Frame {
        std::span<const unsigned> symbols;
        std::size_t offset;
        bool children_done;
    };
    std::vector<Frame> stack{{symbols, offset, false}};
    while (!stack.empty()) {
        const auto frame = stack.back();
        stack.pop_back();
        if (frame.symbols.size() < 2) continue;
        const auto split = frame.symbols.size() / 2;
        const auto left = frame.symbols.first(split);
        const auto right = frame.symbols.subspan(split);
        if (frame.children_done) {
            split_crossings(left, right, frame.offset, output);
            continue;
        }
        stack.push_back({frame.symbols, frame.offset, true});
        stack.push_back({right, frame.offset + split, false});
        stack.push_back({left, frame.offset, false});
    }
}
// docs:end repetition-splits-iterative

inline std::vector<unsigned> bytes_to_symbols(std::string_view text) {
    std::vector<unsigned> symbols;
    symbols.reserve(text.size());
    for (auto c : text) symbols.push_back(static_cast<unsigned char>(c));
    return symbols;
}

}  // namespace repetition_detail

// Each start in [first,last) yields two adjacent equal substrings of length period.
inline std::vector<RepetitionGroup> tandem_repetition_groups(std::string_view text) {
    const auto symbols = repetition_detail::bytes_to_symbols(text);
    std::vector<RepetitionGroup> output;
    repetition_detail::recurse(symbols, 0, output);
    return output;
}

inline std::vector<RepetitionGroup> tandem_repetition_groups_iterative(std::string_view text) {
    const auto symbols = repetition_detail::bytes_to_symbols(text);
    std::vector<RepetitionGroup> output;
    repetition_detail::iterate(symbols, 0, output);
    return output;
}

}  // namespace cp
