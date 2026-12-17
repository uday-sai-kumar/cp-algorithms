#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
using RealMatrix = std::vector<std::vector<double>>;

enum class LinearStatus { unique, infinite, inconsistent };
struct LinearSolution {
    LinearStatus status;
    std::vector<double> values;  // One solution with free variables set to zero.
    std::size_t rank;
};

namespace math_detail {
inline std::size_t check_real_matrix(const RealMatrix& matrix, double epsilon) {
    if (!std::isfinite(epsilon) || epsilon < 0) {
        throw std::invalid_argument("invalid absolute pivot tolerance");
    }
    const auto width = matrix.empty() ? 0 : matrix.front().size();
    for (const auto& row : matrix) {
        if (row.size() != width ||
            std::ranges::any_of(row, [](double entry) { return !std::isfinite(entry); })) {
            throw std::invalid_argument("matrix must be rectangular and finite");
        }
    }
    return width;
}

struct Echelon {
    std::vector<std::size_t> pivots;
    int sign = 1;
};

inline Echelon row_echelon(RealMatrix& matrix, std::size_t columns, double epsilon) {
    Echelon result;
    for (std::size_t col = 0; col < columns; ++col) {
        const auto row = result.pivots.size();
        if (row == matrix.size()) break;
        auto best = row;
        for (auto i = row + 1; i < matrix.size(); ++i) {
            if (std::abs(matrix[i][col]) > std::abs(matrix[best][col])) best = i;
        }
        if (std::abs(matrix[best][col]) <= epsilon) continue;
        if (best != row) {
            std::swap(matrix[best], matrix[row]);
            result.sign = -result.sign;
        }
        result.pivots.push_back(col);
        for (auto i = row + 1; i < matrix.size(); ++i) {
            const auto scale = matrix[i][col] / matrix[row][col];
            matrix[i][col] = 0;
            for (auto j = col + 1; j < matrix[i].size(); ++j) {
                matrix[i][j] -= scale * matrix[row][j];
            }
        }
    }
    return result;
}
}  // namespace math_detail

inline std::size_t matrix_rank(RealMatrix matrix, double epsilon = 1e-10) {
    const auto columns = math_detail::check_real_matrix(matrix, epsilon);
    return math_detail::row_echelon(matrix, columns, epsilon).pivots.size();
}

inline double determinant(RealMatrix matrix, double epsilon = 1e-10) {
    const auto columns = math_detail::check_real_matrix(matrix, epsilon);
    if (columns != matrix.size()) throw std::invalid_argument("matrix must be square");
    const auto echelon = math_detail::row_echelon(matrix, columns, epsilon);
    if (echelon.pivots.size() != columns) return 0;
    double result = echelon.sign;
    for (std::size_t i = 0; i < columns; ++i) result *= matrix[i][i];
    return result;
}

// Crout LU stores L with its diagonal and U with an implicit unit diagonal.
inline double determinant_crout(RealMatrix matrix, double epsilon = 1e-10) {
    const auto n = math_detail::check_real_matrix(matrix, epsilon);
    if (n != matrix.size()) throw std::invalid_argument("matrix must be square");
    double result = 1;
    for (std::size_t i = 0; i < n; ++i) {
        auto best = i;
        for (auto row = i; row < n; ++row) {
            for (std::size_t k = 0; k < i; ++k) {
                matrix[row][i] -= matrix[row][k] * matrix[k][i];
            }
            if (std::abs(matrix[row][i]) > std::abs(matrix[best][i])) best = row;
        }
        if (std::abs(matrix[best][i]) <= epsilon) return 0;
        if (best != i) {
            std::swap(matrix[best], matrix[i]);
            result = -result;
        }
        const auto pivot = matrix[i][i];
        result *= pivot;
        for (auto column = i + 1; column < n; ++column) {
            for (std::size_t k = 0; k < i; ++k) {
                matrix[i][column] -= matrix[i][k] * matrix[k][column];
            }
            matrix[i][column] /= pivot;
        }
    }
    return result;
}

inline LinearSolution solve_linear(RealMatrix matrix, const std::vector<double>& rhs,
                                   double epsilon = 1e-10) {
    const auto columns = math_detail::check_real_matrix(matrix, epsilon);
    if (rhs.size() != matrix.size() ||
        std::ranges::any_of(rhs, [](double entry) { return !std::isfinite(entry); })) {
        throw std::invalid_argument("invalid right-hand side");
    }
    for (std::size_t row = 0; row < matrix.size(); ++row) matrix[row].push_back(rhs[row]);
    const auto echelon = math_detail::row_echelon(matrix, columns, epsilon);
    const auto rank = echelon.pivots.size();
    for (auto row = rank; row < matrix.size(); ++row) {
        if (std::abs(matrix[row].back()) > epsilon) {
            return {LinearStatus::inconsistent, {}, rank};
        }
    }
    std::vector<double> values(columns);
    for (auto end = rank; end > 0; --end) {
        const auto row = end - 1;
        const auto col = echelon.pivots[row];
        auto value = matrix[row].back();
        for (auto j = col + 1; j < columns; ++j) value -= matrix[row][j] * values[j];
        values[col] = value / matrix[row][col];
    }
    return {rank == columns ? LinearStatus::unique : LinearStatus::infinite,
            std::move(values), rank};
}
}  // namespace cp
