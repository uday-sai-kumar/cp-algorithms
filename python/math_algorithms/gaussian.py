"""Partial-pivot Gaussian elimination with absolute pivot tolerance."""

from math import isfinite


def _copy_matrix(matrix: list[list[float]], epsilon: float) -> tuple[list[list[float]], int]:
    if not isfinite(epsilon) or epsilon < 0:
        raise ValueError("invalid absolute pivot tolerance")
    width = len(matrix[0]) if matrix else 0
    if any(len(row) != width or not all(map(isfinite, row)) for row in matrix):
        raise ValueError("matrix must be rectangular and finite")
    return [list(row) for row in matrix], width


def _echelon(
    matrix: list[list[float]], columns: int, epsilon: float
) -> tuple[list[int], int]:
    pivots = []
    sign = 1
    for col in range(columns):
        row = len(pivots)
        if row == len(matrix):
            break
        best = max(range(row, len(matrix)), key=lambda i: abs(matrix[i][col]))
        if abs(matrix[best][col]) <= epsilon:
            continue
        if best != row:
            matrix[best], matrix[row] = matrix[row], matrix[best]
            sign = -sign
        pivots.append(col)
        for i in range(row + 1, len(matrix)):
            scale = matrix[i][col] / matrix[row][col]
            matrix[i][col] = 0
            for j in range(col + 1, len(matrix[i])):
                matrix[i][j] -= scale * matrix[row][j]
    return pivots, sign


def matrix_rank(matrix: list[list[float]], epsilon: float = 1e-10) -> int:
    work, width = _copy_matrix(matrix, epsilon)
    pivots, _ = _echelon(work, width, epsilon)
    return len(pivots)


def determinant(matrix: list[list[float]], epsilon: float = 1e-10) -> float:
    work, width = _copy_matrix(matrix, epsilon)
    if width != len(work):
        raise ValueError("matrix must be square")
    pivots, sign = _echelon(work, width, epsilon)
    if len(pivots) != width:
        return 0.0
    result = float(sign)
    for i in range(width):
        result *= work[i][i]
    return result


def determinant_crout(matrix: list[list[float]], epsilon: float = 1e-10) -> float:
    """Compute a determinant by pivoted Crout LU with an implicit unit U diagonal."""
    work, n = _copy_matrix(matrix, epsilon)
    if n != len(work):
        raise ValueError("matrix must be square")
    result = 1.0
    for i in range(n):
        for row in range(i, n):
            work[row][i] -= sum(work[row][k] * work[k][i] for k in range(i))
        best = max(range(i, n), key=lambda row: abs(work[row][i]))
        if abs(work[best][i]) <= epsilon:
            return 0.0
        if best != i:
            work[best], work[i] = work[i], work[best]
            result = -result
        pivot = work[i][i]
        result *= pivot
        for column in range(i + 1, n):
            correction = sum(work[i][k] * work[k][column] for k in range(i))
            work[i][column] = (work[i][column] - correction) / pivot
    return result


def solve_linear(
    matrix: list[list[float]], rhs: list[float], epsilon: float = 1e-10
) -> tuple[str, list[float], int]:
    """Return status, one solution with free variables set to zero, and rank."""
    work, width = _copy_matrix(matrix, epsilon)
    if len(rhs) != len(work) or not all(map(isfinite, rhs)):
        raise ValueError("invalid right-hand side")
    for row, entry in zip(work, rhs):
        row.append(entry)
    pivots, _ = _echelon(work, width, epsilon)
    rank = len(pivots)
    if any(abs(row[-1]) > epsilon for row in work[rank:]):
        return "inconsistent", [], rank
    values = [0.0] * width
    for row in range(rank - 1, -1, -1):
        col = pivots[row]
        rest = sum(work[row][j] * values[j] for j in range(col + 1, width))
        values[col] = (work[row][-1] - rest) / work[row][col]
    return ("unique" if rank == width else "infinite"), values, rank
