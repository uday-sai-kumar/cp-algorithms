"""Rolling-row edit distance and longest common subsequence length."""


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
