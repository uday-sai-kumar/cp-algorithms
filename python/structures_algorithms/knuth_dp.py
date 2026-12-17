"""Knuth optimization for interval merge costs with monotone rightmost argmins."""

from collections.abc import Callable


def knuth_merge_cost(size: int, cost: Callable[[int, int], int]) -> int:
    """Minimize merge charges on [0, size) under the Knuth split condition."""
    if size < 0:
        raise ValueError("negative size")
    if size <= 1:
        return 0
    dp = [[0] * (size + 1) for _ in range(size + 1)]
    split = [[0] * (size + 1) for _ in range(size + 1)]
    for i in range(size):
        split[i][i + 1] = i + 1
    for length in range(2, size + 1):
        for left in range(size - length + 1):
            right = left + length
            first = max(left + 1, split[left][right - 1])
            last = min(right - 1, split[left + 1][right])
            if first > last:
                raise ValueError("empty Knuth split interval")
            best = dp[left][first] + dp[first][right]
            chosen = first
            for k in range(first + 1, last + 1):
                score = dp[left][k] + dp[k][right]
                if score <= best:
                    best, chosen = score, k
            dp[left][right] = best + cost(left, right)
            split[left][right] = chosen
    return dp[0][size]
