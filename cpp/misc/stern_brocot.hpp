#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

using RationalRun = std::pair<char, std::uint64_t>;
using NonnegativeFraction = std::pair<std::uint64_t, std::uint64_t>;

namespace stern_brocot_detail {

inline RationalRun descend(std::uint64_t& numerator, std::uint64_t& denominator) {
    if (numerator < denominator) {
        const auto steps = (denominator - 1) / numerator;
        denominator -= steps * numerator;
        return {'L', steps};
    }
    const auto steps = (numerator - 1) / denominator;
    numerator -= steps * denominator;
    return {'R', steps};
}

inline void prepend(NonnegativeFraction& fraction, RationalRun run) {
    const auto [direction, steps] = run;
    if ((direction != 'L' && direction != 'R') || steps == 0) {
        throw std::invalid_argument("invalid run");
    }
    auto& [numerator, denominator] = fraction;
    auto& growing = direction == 'R' ? numerator : denominator;
    const auto fixed = direction == 'R' ? denominator : numerator;
    if (steps > (std::numeric_limits<std::uint64_t>::max() - growing) / fixed) {
        throw std::overflow_error("fraction exceeds uint64");
    }
    growing += steps * fixed;
}

}  // namespace stern_brocot_detail

// docs:begin stern-path-iterative
inline std::vector<RationalRun> stern_brocot_path(std::uint64_t numerator,
                                                  std::uint64_t denominator) {
    if (numerator == 0 || denominator == 0) {
        throw std::invalid_argument("expected positive rational");
    }
    std::vector<RationalRun> path;
    while (numerator != denominator) {
        path.push_back(stern_brocot_detail::descend(numerator, denominator));
    }
    return path;
}
// docs:end stern-path-iterative

// docs:begin stern-path-recursive
inline std::vector<RationalRun> stern_brocot_path_recursive(std::uint64_t numerator,
                                                            std::uint64_t denominator) {
    if (numerator == 0 || denominator == 0) {
        throw std::invalid_argument("expected positive rational");
    }
    std::vector<RationalRun> path;
    const auto encode = [&](const auto& self, std::uint64_t p, std::uint64_t q) -> void {
        if (p == q) return;
        path.push_back(stern_brocot_detail::descend(p, q));
        self(self, p, q);
    };
    encode(encode, numerator, denominator);
    return path;
}
// docs:end stern-path-recursive

// docs:begin stern-decode-iterative
inline NonnegativeFraction stern_brocot_decode(const std::vector<RationalRun>& path) {
    NonnegativeFraction fraction{1, 1};
    for (auto it = path.rbegin(); it != path.rend(); ++it) {
        stern_brocot_detail::prepend(fraction, *it);
    }
    return fraction;
}
// docs:end stern-decode-iterative

// docs:begin stern-decode-recursive
inline NonnegativeFraction stern_brocot_decode_recursive(const std::vector<RationalRun>& path) {
    const auto decode = [&](const auto& self, std::size_t index) -> NonnegativeFraction {
        if (index == path.size()) return {1, 1};
        auto tail = self(self, index + 1);
        stern_brocot_detail::prepend(tail, path[index]);
        return tail;
    };
    return decode(decode, 0);
}
// docs:end stern-decode-recursive

inline std::vector<NonnegativeFraction> farey_sequence(std::uint32_t order) {
    if (order == 0) throw std::invalid_argument("expected positive order");
    std::vector<NonnegativeFraction> sequence{{0, 1}};
    std::uint64_t a = 0, b = 1, c = 1, d = order;
    while (true) {
        sequence.emplace_back(c, d);
        if (c == d) break;
        const auto steps = (order + b) / d;
        const auto numerator = steps * c - a;
        const auto denominator = steps * d - b;
        a = c;
        b = d;
        c = numerator;
        d = denominator;
    }
    return sequence;
}

}  // namespace cp
