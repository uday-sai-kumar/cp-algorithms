"""Rectangular modular matrix multiplication and square matrix powers."""


def _columns(matrix: list[list[int]]) -> int:
    if not matrix or not matrix[0]:
        raise ValueError("matrix must have positive dimensions")
    width = len(matrix[0])
    if any(len(row) != width for row in matrix):
        raise ValueError("ragged matrix")
    return width


def matrix_multiply_mod(
    left: list[list[int]], right: list[list[int]], modulus: int
) -> list[list[int]]:
    width = _columns(right)
    if modulus <= 0 or _columns(left) != len(right):
        raise ValueError("need positive modulus and compatible dimensions")
    result = [[0] * width for _ in left]
    for out_row, left_row in zip(result, left):
        for value, right_row in zip(left_row, right):
            if value:
                for col, entry in enumerate(right_row):
                    out_row[col] = (out_row[col] + value * entry) % modulus
    return result


# docs:begin matrix-power-iterative
def matrix_power_mod(
    base: list[list[int]], exponent: int, modulus: int
) -> list[list[int]]:
    if modulus <= 0 or exponent < 0 or _columns(base) != len(base):
        raise ValueError("need positive modulus, nonnegative exponent and square matrix")
    size = len(base)
    result = [[int(i == j) % modulus for j in range(size)] for i in range(size)]
    while exponent:
        if exponent & 1:
            result = matrix_multiply_mod(result, base, modulus)
        exponent >>= 1
        if exponent:
            base = matrix_multiply_mod(base, base, modulus)
    return result
# docs:end matrix-power-iterative


# docs:begin matrix-power-recursive
def matrix_power_mod_recursive(
    base: list[list[int]], exponent: int, modulus: int
) -> list[list[int]]:
    if modulus <= 0 or exponent < 0 or _columns(base) != len(base):
        raise ValueError("need positive modulus, nonnegative exponent and square matrix")
    size = len(base)

    def power(e: int) -> list[list[int]]:
        if e == 0:
            return [[int(i == j) % modulus for j in range(size)] for i in range(size)]
        half = power(e // 2)
        square = matrix_multiply_mod(half, half, modulus)
        return matrix_multiply_mod(square, base, modulus) if e & 1 else square

    return power(exponent)
# docs:end matrix-power-recursive
