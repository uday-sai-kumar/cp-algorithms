#pragma once

#include <cmath>
#include <cstddef>
#include <numeric>
#include <optional>
#include <stdexcept>

namespace cp {
// Convergence here means absolute residual at most tolerance.
template<class Function, class Derivative>
std::optional<double> newton_root(Function f, Derivative derivative, double x,
                                  double tolerance = 1e-10, unsigned steps = 50) {
    if (!std::isfinite(x) || !std::isfinite(tolerance) || tolerance <= 0) {
        throw std::invalid_argument("invalid initial estimate or tolerance");
    }
    while (true) {
        const auto value = f(x);
        if (!std::isfinite(value)) return std::nullopt;
        if (std::abs(value) <= tolerance) return x;
        if (steps == 0) return std::nullopt;
        const auto slope = derivative(x);
        if (!std::isfinite(slope) || slope == 0) return std::nullopt;
        const auto next = x - value / slope;
        if (!std::isfinite(next) || next == x) return std::nullopt;
        x = next;
        --steps;
    }
}

template<class Function>
double bisect_root(Function f, double left, double right, unsigned steps = 80) {
    if (!std::isfinite(left) || !std::isfinite(right) || left > right) {
        throw std::invalid_argument("invalid interval");
    }
    const double initial_left = f(left), initial_right = f(right);
    if (!std::isfinite(initial_left) || !std::isfinite(initial_right)) {
        throw std::domain_error("nonfinite function evaluation");
    }
    if (initial_left == 0) return left;
    if (initial_right == 0) return right;
    if (std::signbit(initial_left) == std::signbit(initial_right)) {
        throw std::invalid_argument("root must be bracketed by opposite signs");
    }
    for (unsigned i = 0; i < steps; ++i) {
        const auto mid = std::midpoint(left, right);
        if (mid == left || mid == right) break;
        const double value = f(mid);
        if (!std::isfinite(value)) throw std::domain_error("nonfinite function evaluation");
        if (value == 0) return mid;
        if (std::signbit(value) == std::signbit(initial_left)) left = mid;
        else right = mid;
    }
    return std::midpoint(left, right);
}

template<class Function>
double simpson_integral(Function f, double left, double right, std::size_t panels) {
    if (!std::isfinite(left) || !std::isfinite(right) || panels == 0 || panels % 2 != 0) {
        throw std::invalid_argument("need finite endpoints and a positive even panel count");
    }
    if (left == right) return 0;
    const auto count = static_cast<long double>(panels);
    const auto step = static_cast<long double>(right) / count - left / count;
    auto sample = [&f](double at) {
        const double value = f(at);
        if (!std::isfinite(value)) throw std::domain_error("nonfinite function evaluation");
        return static_cast<long double>(value);
    };
    long double total = sample(left) + sample(right);
    for (std::size_t i = 1; i < panels; ++i) {
        const auto fraction = static_cast<double>(static_cast<long double>(i) / count);
        total += (i % 2 == 0 ? 2 : 4) * sample(std::lerp(left, right, fraction));
    }
    const auto result = static_cast<double>(step / 3 * total);
    if (!std::isfinite(result)) throw std::overflow_error("nonfinite integral");
    return result;
}
}  // namespace cp
