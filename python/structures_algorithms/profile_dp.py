"""Count 1x2 domino tilings by row profiles, modulo a positive integer."""


def domino_tilings(height: int, width: int,
                    modulus: int = 1_000_000_007) -> int:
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
    transitions: list[list[int]] = [[] for _ in range(masks)]

    def fill_row(col: int, occupied: int, next_mask: int, dest: list[int]) -> None:
        if col == width:
            dest.append(next_mask)
            return
        bit = 1 << col
        if occupied & bit:
            fill_row(col + 1, occupied, next_mask, dest)
            return
        fill_row(col + 1, occupied, next_mask | bit, dest)
        if col + 1 < width and not (occupied & (bit << 1)):
            fill_row(col + 2, occupied, next_mask, dest)

    for mask in range(masks):
        fill_row(0, mask, 0, transitions[mask])

    current = [1 % modulus] + [0] * (masks - 1)
    for _ in range(height):
        following = [0] * masks
        for mask, count in enumerate(current):
            if count:
                for successor in transitions[mask]:
                    following[successor] = (following[successor] + count) % modulus
        current = following
    return current[0]
