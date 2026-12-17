#pragma once

#include <cmath>
#include <cstdint>
#include <numeric>
#include <stdexcept>

namespace cp {
// pred is monotone false-to-true on [lo, hi). hi is the not-found result.
// docs:begin first-true-iterative
template<class Predicate>
std::int64_t first_true(std::int64_t lo, std::int64_t hi, Predicate pred) {
    if (lo > hi) throw std::invalid_argument("reversed interval");
    while (lo < hi) {
        const auto mid = std::midpoint(lo, hi);
        if (pred(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
// docs:end first-true-iterative

// docs:begin first-true-recursive
template<class Predicate>
std::int64_t first_true_recursive(std::int64_t lo, std::int64_t hi, Predicate pred) {
    if (lo > hi) throw std::invalid_argument("reversed interval");
    auto search = [&](auto&& self, std::int64_t left, std::int64_t right) -> std::int64_t {
        if (left == right) return left;
        const auto mid = std::midpoint(left, right);
        if (pred(mid)) return self(self, left, mid);
        return self(self, mid + 1, right);
    };
    return search(search, lo, hi);
}
// docs:end first-true-recursive

// Closed interval, strictly decreasing then flat at the minimum then
// strictly increasing. Returns the leftmost minimizer.
template<class Function>
std::int64_t ternary_min_integer(std::int64_t lo, std::int64_t hi, Function f) {
    if (lo > hi) throw std::invalid_argument("reversed interval");
    while (true) {
        const auto span = static_cast<std::uint64_t>(hi) - static_cast<std::uint64_t>(lo);
        if (span <= 2) break;
        const auto third = static_cast<std::int64_t>(span / 3);
        const auto p = lo + third;
        const auto q = hi - third;
        if (f(p) > f(q)) lo = p + 1;
        else hi = q;
    }
    auto best = lo;
    for (; lo < hi;) {
        ++lo;
        if (f(lo) < f(best)) best = lo;
    }
    return best;
}

// Closed interval; the function is finite and strictly unimodal off its minimum.
template<class Function>
double ternary_min_real(double lo, double hi, Function f, unsigned iterations = 80) {
    if (!std::isfinite(lo) || !std::isfinite(hi) || lo > hi) {
        throw std::invalid_argument("invalid interval");
    }
    for (unsigned i = 0; i < iterations; ++i) {
        const auto p = std::lerp(lo, hi, 1.0 / 3);
        const auto q = std::lerp(lo, hi, 2.0 / 3);
        if (p == q) break;
        if (f(p) > f(q)) lo = p;
        else hi = q;
    }
    return std::midpoint(lo, hi);
}
}  // namespace cp
