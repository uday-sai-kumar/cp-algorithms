"""Check 15-puzzle solvability for the goal 1 through 15 followed by blank 0."""

from collections.abc import Sequence


def is_15_puzzle_solvable(board: Sequence[int]) -> bool:
    if len(board) != 16 or set(board) != set(range(16)):
        raise ValueError("expected each tile 0 through 15 once")
    blank = board.index(0)
    inversions = sum(
        1 for i, tile in enumerate(board)
        for j in range(i + 1, 16) if 0 < board[j] < tile
    )
    row_from_bottom = 4 - blank // 4
    return (inversions + row_from_bottom) % 2 == 1
