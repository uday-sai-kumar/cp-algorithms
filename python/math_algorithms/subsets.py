"""Gray-code conversion, submask iteration, and lexicographic combinations."""

from collections.abc import Iterator


def bit_count(value: int) -> int:
    if value < 0:
        raise ValueError("negative mask")
    result = 0
    while value:
        value &= value - 1
        result += 1
    return result


def is_power_of_two(value: int) -> bool:
    return value > 0 and (value & (value - 1)) == 0


def lowest_set_bit(value: int) -> int:
    if value < 0:
        raise ValueError("negative mask")
    return value & -value


def gray_encode(value: int) -> int:
    if value < 0:
        raise ValueError("negative mask")
    return value ^ (value >> 1)


def gray_decode(gray: int) -> int:
    if gray < 0:
        raise ValueError("negative mask")
    decoded = 0
    while gray:
        decoded ^= gray
        gray >>= 1
    return decoded


def submasks(mask: int) -> Iterator[int]:
    if mask < 0:
        raise ValueError("negative mask")
    submask = mask
    while submask:
        yield submask
        submask = (submask - 1) & mask
    yield 0


def next_combination(selection: list[int], n: int) -> bool:
    k = len(selection)
    if k > n or any(not 0 <= x < n for x in selection):
        raise ValueError("indices outside the universe")
    if any(a >= b for a, b in zip(selection, selection[1:])):
        raise ValueError("indices must be strictly increasing")
    for i in range(k - 1, -1, -1):
        if selection[i] == n - k + i:
            continue
        selection[i] += 1
        for j in range(i + 1, k):
            selection[j] = selection[j - 1] + 1
        return True
    return False


# docs:begin combinations-iterative
def combinations_iterative(n: int, k: int) -> Iterator[tuple[int, ...]]:
    if n < 0 or k < 0:
        raise ValueError("negative universe or selection size")
    if k > n:
        return
    selection = list(range(k))
    while True:
        yield tuple(selection)
        if not next_combination(selection, n):
            return
# docs:end combinations-iterative


# docs:begin combinations-recursive
def combinations_recursive(n: int, k: int) -> Iterator[tuple[int, ...]]:
    if n < 0 or k < 0:
        raise ValueError("negative universe or selection size")
    if k > n:
        return
    selection: list[int] = []

    def enumerate_from(first: int) -> Iterator[tuple[int, ...]]:
        remaining = k - len(selection)
        if remaining == 0:
            yield tuple(selection)
            return
        for pick in range(first, n - remaining + 1):
            selection.append(pick)
            yield from enumerate_from(pick + 1)
            selection.pop()

    yield from enumerate_from(0)
# docs:end combinations-recursive
