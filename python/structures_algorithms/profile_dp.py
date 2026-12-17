"""Count 1x2 domino tilings by row profiles, modulo a positive integer."""

from collections.abc import Callable


# docs:begin row-transitions-recursive
def _row_transitions(width: int, occupied: int) -> list[int]:
    transitions: list[int] = []

    def fill_row(col: int, next_mask: int) -> None:
        if col == width:
            transitions.append(next_mask)
            return
        bit = 1 << col
        if occupied & bit:
            fill_row(col + 1, next_mask)
            return
        fill_row(col + 1, next_mask | bit)
        if col + 1 < width and not (occupied & (bit << 1)):
            fill_row(col + 2, next_mask)

    fill_row(0, 0)
    return transitions
# docs:end row-transitions-recursive


# docs:begin row-transitions-iterative
def _row_transitions_iterative(width: int, occupied: int) -> list[int]:
    transitions: list[int] = []
    stack = [(0, 0)]
    while stack:
        col, next_mask = stack.pop()
        if col == width:
            transitions.append(next_mask)
            continue
        bit = 1 << col
        if occupied & bit:
            stack.append((col + 1, next_mask))
            continue
        if col + 1 < width and not (occupied & (bit << 1)):
            stack.append((col + 2, next_mask))
        stack.append((col + 1, next_mask | bit))
    return transitions
# docs:end row-transitions-iterative


def domino_tilings(height: int, width: int,
                    modulus: int = 1_000_000_007) -> int:
    return _count_tilings(height, width, modulus, _row_transitions)


def domino_tilings_iterative(height: int, width: int,
                              modulus: int = 1_000_000_007) -> int:
    return _count_tilings(height, width, modulus, _row_transitions_iterative)


def _count_tilings(height: int, width: int, modulus: int,
                   build_row: Callable[[int, int], list[int]]) -> int:
    if height < 0 or width < 0:
        raise ValueError("dimensions must be nonnegative")
    if not 0 < modulus < 1 << 32:
        raise ValueError("modulus must be a positive uint32")
    height, width = max(height, width), min(height, width)
    if width > 12:
        raise ValueError("profile width exceeds 12")
    if width == 0:
        return 1 % modulus
    if height % 2 and width % 2:
        return 0

    masks = 1 << width
    transitions = [build_row(width, mask) for mask in range(masks)]

    current = [1 % modulus] + [0] * (masks - 1)
    for _ in range(height):
        following = [0] * masks
        for mask, count in enumerate(current):
            if count:
                for successor in transitions[mask]:
                    following[successor] = (following[successor] + count) % modulus
        current = following
    return current[0]
