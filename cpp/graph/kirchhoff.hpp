#pragma once

#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// Count spanning trees of an undirected multigraph modulo 1,000,000,007.
inline long long count_spanning_trees(
        int n, const std::vector<std::pair<int, int>>& edges) {
    if (n < 0) throw std::invalid_argument("negative vertex count");
    constexpr long long modulus = 1'000'000'007;
    int size = n == 0 ? 0 : n - 1;
    std::vector cofactor(size, std::vector<long long>(size));
    for (auto [a, b] : edges) {
        if (a < 0 || b < 0 || a >= n || b >= n) throw std::out_of_range("invalid endpoint");
        if (a == b) continue;
        if (a < size) cofactor[a][a] = (cofactor[a][a] + 1) % modulus;
        if (b < size) cofactor[b][b] = (cofactor[b][b] + 1) % modulus;
        if (a < size && b < size) {
            cofactor[a][b] = (cofactor[a][b] + modulus - 1) % modulus;
            cofactor[b][a] = cofactor[a][b];
        }
    }
    if (n == 0) return 0;

    const auto inverse = [=](long long base) {
        long long result = 1;
        for (long long power = modulus - 2; power != 0; power >>= 1) {
            if (power & 1) result = result * base % modulus;
            base = base * base % modulus;
        }
        return result;
    };
    long long determinant = 1;
    for (int column = 0; column < size; ++column) {
        int pivot = column;
        while (pivot < size && cofactor[pivot][column] == 0) ++pivot;
        if (pivot == size) return 0;
        if (pivot != column) {
            std::swap(cofactor[pivot], cofactor[column]);
            determinant = (modulus - determinant) % modulus;
        }
        long long diagonal = cofactor[column][column];
        determinant = determinant * diagonal % modulus;
        long long scale = inverse(diagonal);
        for (int row = column + 1; row < size; ++row) {
            if (cofactor[row][column] == 0) continue;
            long long factor = cofactor[row][column] * scale % modulus;
            for (int j = column + 1; j < size; ++j) {
                long long removed = factor * cofactor[column][j] % modulus;
                cofactor[row][j] = (cofactor[row][j] + modulus - removed) % modulus;
            }
            cofactor[row][column] = 0;
        }
    }
    return determinant;
}

}  // namespace cp
