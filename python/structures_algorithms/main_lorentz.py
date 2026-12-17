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


def _crossing(left: list[int], right: list[int], offset: int, mirrored: bool,
              output: list[RepetitionGroup]) -> None:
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


def _split_crossings(left: list[int], right: list[int], offset: int,
                     output: list[RepetitionGroup]) -> None:
    _crossing(left, right, offset, False, output)
    _crossing(right[::-1], left[::-1], offset, True, output)


# docs:begin repetition-splits-recursive
def _recurse(symbols: list[int], offset: int, output: list[RepetitionGroup]) -> None:
    if len(symbols) < 2:
        return
    middle = len(symbols) // 2
    left, right = symbols[:middle], symbols[middle:]
    _recurse(left, offset, output)
    _recurse(right, offset + middle, output)
    _split_crossings(left, right, offset, output)
# docs:end repetition-splits-recursive


# docs:begin repetition-splits-iterative
def _iterate(symbols: list[int], offset: int, output: list[RepetitionGroup]) -> None:
    stack = [(symbols, offset, False)]
    while stack:
        symbols, offset, children_done = stack.pop()
        if len(symbols) < 2:
            continue
        middle = len(symbols) // 2
        left, right = symbols[:middle], symbols[middle:]
        if children_done:
            _split_crossings(left, right, offset, output)
            continue
        stack.append((symbols, offset, True))
        stack.append((right, offset + middle, False))
        stack.append((left, offset, False))
# docs:end repetition-splits-iterative


def tandem_repetition_groups(text: bytes) -> list[RepetitionGroup]:
    """Expand each group's start interval [first, last) at its stated period."""
    output: list[RepetitionGroup] = []
    _recurse(list(text), 0, output)
    return output


def tandem_repetition_groups_iterative(text: bytes) -> list[RepetitionGroup]:
    output: list[RepetitionGroup] = []
    _iterate(list(text), 0, output)
    return output
