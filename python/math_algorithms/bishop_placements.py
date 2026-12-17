"""Count non-attacking bishops with a diagonal recurrence for each color."""


def bishop_placements(board: int, count: int, modulus: int) -> int:
    if board < 0 or count < 0 or modulus <= 0:
        raise ValueError("need nonnegative sizes and positive modulus")
    if count == 0:
        return 1 % modulus
    if board < 2:
        return int(board == count == 1) % modulus
    diagonals = 2 * board - 1
    if count >= diagonals:
        return 0
    ways = []
    for color in (0, 1):
        lengths = sorted(min(d + 1, diagonals - d) for d in range(color, diagonals, 2))
        dp = [1 % modulus] + [0] * count
        for length in lengths:
            for k in range(min(count, length), 0, -1):
                dp[k] = (dp[k] + dp[k - 1] * (length - k + 1)) % modulus
        ways.append(dp)
    return sum(ways[0][a] * ways[1][count - a] for a in range(count + 1)) % modulus
