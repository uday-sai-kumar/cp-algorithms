"""Rolling-row edit distance and longest common subsequence length."""

from functools import cache


# docs:begin edit-distance-iterative
def edit_distance(a: str, b: str) -> int:
    if len(a) < len(b):
        a, b = b, a
    row = list(range(len(b) + 1))
    for x in a:
        diagonal = row[0]
        row[0] += 1
        for j, y in enumerate(b, 1):
            above = row[j]
            row[j] = min(row[j - 1] + 1, above + 1, diagonal + (x != y))
            diagonal = above
    return row[-1]
# docs:end edit-distance-iterative


# docs:begin edit-distance-recursive
def edit_distance_recursive(a: str, b: str) -> int:
    @cache
    def distance(i: int, j: int) -> int:
        if i == len(a):
            return len(b) - j
        if j == len(b):
            return len(a) - i
        diagonal = distance(i + 1, j + 1)
        if a[i] == b[j]:
            return diagonal
        return 1 + min(diagonal, distance(i + 1, j), distance(i, j + 1))

    return distance(0, 0)
# docs:end edit-distance-recursive


# docs:begin lcs-length-iterative
def lcs_length(a: str, b: str) -> int:
    if len(a) < len(b):
        a, b = b, a
    row = [0] * (len(b) + 1)
    for x in a:
        diagonal = 0
        for j, y in enumerate(b, 1):
            above = row[j]
            row[j] = diagonal + 1 if x == y else max(above, row[j - 1])
            diagonal = above
    return row[-1]
# docs:end lcs-length-iterative


# docs:begin lcs-length-recursive
def lcs_length_recursive(a: str, b: str) -> int:
    @cache
    def length(i: int, j: int) -> int:
        if i == len(a) or j == len(b):
            return 0
        if a[i] == b[j]:
            return 1 + length(i + 1, j + 1)
        return max(length(i + 1, j), length(i, j + 1))

    return length(0, 0)
# docs:end lcs-length-recursive
