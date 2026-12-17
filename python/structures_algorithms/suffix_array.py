"""Suffix ranks by doubling and adjacent common prefixes by Kasai's method."""

from collections.abc import Sequence


def suffix_array(text: str) -> list[int]:
    n = len(text)
    rank = [ord(char) + 1 for char in text]
    order = list(range(n))
    width = 1
    while width < n:
        def key(i: int) -> tuple[int, int]:
            return rank[i], rank[i + width] if i + width < n else 0

        order.sort(key=key)
        following = [0] * n
        following[order[0]] = 1
        for previous, current in zip(order, order[1:]):
            following[current] = following[previous] + (key(previous) != key(current))
        rank = following
        if rank[order[-1]] == n:
            break
        width *= 2
    return order


def lcp_array(text: str, order: Sequence[int]) -> list[int]:
    """Return common prefix lengths of neighboring suffixes in sorted order."""
    n = len(text)
    if len(order) != n:
        raise ValueError("suffix array length mismatch")
    position = [-1] * n
    for rank, start in enumerate(order):
        if not 0 <= start < n or position[start] != -1:
            raise ValueError("suffix array must be a permutation")
        position[start] = rank
    result = [0] * (n - 1)
    common = 0
    for i, rank in enumerate(position):
        if rank + 1 == n:
            common = 0
            continue
        neighbor = order[rank + 1]
        while (i + common < n and neighbor + common < n
               and text[i + common] == text[neighbor + common]):
            common += 1
        result[rank] = common
        common = max(0, common - 1)
    return result
