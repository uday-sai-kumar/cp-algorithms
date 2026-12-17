"""Euclidean GCD, LCM, and signed Bezout coefficients."""


# docs:begin gcd-iterative
def gcd_euclid(a: int, b: int) -> int:
    a, b = abs(a), abs(b)
    while b:
        a, b = b, a % b
    return a
# docs:end gcd-iterative

# docs:begin gcd-recursive
def gcd_recursive(a: int, b: int) -> int:
    a, b = abs(a), abs(b)
    return a if b == 0 else gcd_recursive(b, a % b)
# docs:end gcd-recursive

def lcm_checked(a: int, b: int) -> int:
    return abs(a // gcd_euclid(a, b) * b) if a and b else 0


# docs:begin extended-gcd-iterative
def extended_gcd(a: int, b: int) -> tuple[int, int, int]:
    """Return (g, x, y) with a*x + b*y == g >= 0."""
    r, next_r = abs(a), abs(b)
    x, next_x = 1, 0
    y, next_y = 0, 1
    while next_r:
        quotient, remainder = divmod(r, next_r)
        r, next_r = next_r, remainder
        x, next_x = next_x, x - quotient * next_x
        y, next_y = next_y, y - quotient * next_y
    return r, -x if a < 0 else x, -y if b < 0 else y
# docs:end extended-gcd-iterative


# docs:begin extended-gcd-recursive
def extended_gcd_recursive(a: int, b: int) -> tuple[int, int, int]:
    """Return (g, x, y) with a*x + b*y == g >= 0."""
    def solve(r: int, s: int) -> tuple[int, int, int]:
        if s == 0:
            return r, 1, 0
        gcd, x, y = solve(s, r % s)
        return gcd, y, x - (r // s) * y

    gcd, x, y = solve(abs(a), abs(b))
    return gcd, -x if a < 0 else x, -y if b < 0 else y
# docs:end extended-gcd-recursive
