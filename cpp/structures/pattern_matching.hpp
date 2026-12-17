#pragma once

#include <algorithm>
#include <cstddef>
#include <string_view>
#include <vector>

namespace cp {

inline std::vector<std::size_t> prefix_function(std::string_view text) {
    std::vector<std::size_t> prefix(text.size());
    for (std::size_t i = 1; i < text.size(); ++i) {
        auto matched = prefix[i - 1];
        while (matched && text[i] != text[matched]) matched = prefix[matched - 1];
        if (text[i] == text[matched]) ++matched;
        prefix[i] = matched;
    }
    return prefix;
}

inline std::vector<std::size_t> z_function(std::string_view text) {
    std::vector<std::size_t> lengths(text.size());
    std::size_t left = 0, right = 0;
    for (std::size_t i = 1; i < text.size(); ++i) {
        auto length = i < right ? std::min(right - i, lengths[i - left]) : 0;
        while (length < text.size() - i && text[length] == text[i + length]) ++length;
        lengths[i] = length;
        if (i + length > right) {
            left = i;
            right = i + length;
        }
    }
    return lengths;
}

inline std::vector<std::size_t> kmp_matches(std::string_view text,
                                             std::string_view pattern) {
    std::vector<std::size_t> starts;
    if (pattern.empty()) {
        for (std::size_t i = 0; i < text.size(); ++i) starts.push_back(i);
        starts.push_back(text.size());
        return starts;
    }
    const auto prefix = prefix_function(pattern);
    std::size_t matched = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        while (matched && text[i] != pattern[matched]) matched = prefix[matched - 1];
        if (text[i] == pattern[matched]) ++matched;
        if (matched == pattern.size()) {
            starts.push_back(i + 1 - matched);
            matched = prefix[matched - 1];
        }
    }
    return starts;
}

}  // namespace cp
