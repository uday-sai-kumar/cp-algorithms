"""Compact Main–Lorentz groups for adjacent equal substrings of bytes."""

from typing import NamedTuple


class RepetitionGroup(NamedTuple):
    first: int
    last: int
    period: int


def _z(symbols: list[int]) -> list[int]:
    lengths = [0] * len(symbols)
    start = end = 0
    for i in range(1, len(symbols)):
        matched = min(end - i, lengths[i - start]) if i < end else 0
        while i + matched < len(symbols) and symbols[matched] == symbols[i + matched]:
            matched += 1
        lengths[i] = matched
        if i + matched > end:
            start, end = i, i + matched
    return lengths


def tandem_repetition_groups(text: bytes) -> list[RepetitionGroup]:
    """Expand each group's start interval [first, last) at its stated period."""
    output: list[RepetitionGroup] = []

    def crossing(left: list[int], right: list[int], offset: int,
                 mirrored: bool) -> None:
        backward = _z(left[::-1])
        forward = _z(right + [256] + left)
        size = len(left) + len(right)
        for period in range(1, min(len(left), size // 2) + 1):
            anchor = len(left) - period
            before = backward[period] if period < len(backward) else 0
            after = forward[len(right) + 1 + anchor]
            maximum_shift = min(before, period - 1)
            minimum_shift = max(period - after, int(mirrored))
            if minimum_shift > maximum_shift:
                continue
            first, last = anchor - maximum_shift, anchor - minimum_shift
            if mirrored:
                limit = size - 2 * period
                first, last = limit - last, limit - first
            output.append(RepetitionGroup(offset + first, offset + last + 1, period))

    def recurse(symbols: list[int], offset: int) -> None:
        if len(symbols) < 2:
            return
        middle = len(symbols) // 2
        left, right = symbols[:middle], symbols[middle:]
        recurse(left, offset)
        recurse(right, offset + middle)
        crossing(left, right, offset, False)
        crossing(right[::-1], left[::-1], offset, True)

    recurse(list(text), 0)
    return output
