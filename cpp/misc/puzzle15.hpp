#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>

namespace cp {

// Tiles 1..15 are followed by blank 0 in the row-major goal.
inline bool is_15_puzzle_solvable(const std::array<int, 16>& board) {
    std::array<bool, 16> seen{};
    std::size_t blank = 0;
    for (std::size_t i = 0; i < board.size(); ++i) {
        const auto tile = board[i];
        if (tile < 0 || tile > 15 || seen[tile]) {
            throw std::invalid_argument("expected each tile 0 through 15 once");
        }
        seen[tile] = true;
        if (tile == 0) blank = i;
    }
    int parity = 0;
    for (std::size_t i = 0; i < board.size(); ++i) {
        for (std::size_t j = i + 1; j < board.size(); ++j) {
            if (board[j] != 0 && board[i] > board[j]) parity ^= 1;
        }
    }
    const auto row_from_bottom = 4 - blank / 4;
    return (parity + row_from_bottom) % 2 == 1;
}

}  // namespace cp
