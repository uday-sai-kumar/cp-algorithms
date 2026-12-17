"""Kirchhoff's matrix-tree theorem modulo a fixed prime."""

from collections.abc import Sequence

_MODULUS = 1_000_000_007


def count_spanning_trees(n: int, edges: Sequence[tuple[int, int]]) -> int:
    """Count spanning trees of an undirected multigraph modulo 1,000,000,007."""
    if n < 0:
        raise ValueError("negative vertex count")
    size = max(0, n - 1)
    cofactor = [[0] * size for _ in range(size)]
    for a, b in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("invalid endpoint")
        if a == b:
            continue
        if a < size:
            cofactor[a][a] = (cofactor[a][a] + 1) % _MODULUS
        if b < size:
            cofactor[b][b] = (cofactor[b][b] + 1) % _MODULUS
        if a < size and b < size:
            cofactor[a][b] = (cofactor[a][b] - 1) % _MODULUS
            cofactor[b][a] = cofactor[a][b]
    if n == 0:
        return 0

    determinant = 1
    for column in range(size):
        pivot = next((row for row in range(column, size) if cofactor[row][column]), None)
        if pivot is None:
            return 0
        if pivot != column:
            cofactor[column], cofactor[pivot] = cofactor[pivot], cofactor[column]
            determinant = -determinant % _MODULUS
        diagonal = cofactor[column][column]
        determinant = determinant * diagonal % _MODULUS
        scale = pow(diagonal, _MODULUS - 2, _MODULUS)
        for row in range(column + 1, size):
            if not cofactor[row][column]:
                continue
            factor = cofactor[row][column] * scale % _MODULUS
            for j in range(column + 1, size):
                cofactor[row][j] = (cofactor[row][j] - factor * cofactor[column][j]) % _MODULUS
            cofactor[row][column] = 0
    return determinant
