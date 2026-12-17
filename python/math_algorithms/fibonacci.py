"""Fibonacci by fast doubling."""


def fibonacci_mod(n: int, modulus: int) -> int:
    if n < 0 or modulus <= 0:
        raise ValueError("need nonnegative index and positive modulus")
    a, b = 0, 1 % modulus
    for bit in bin(n)[2:]:
        doubled = a * (2 * b - a) % modulus
        following = (a * a + b * b) % modulus
        if bit == "0":
            a, b = doubled, following
        else:
            a, b = following, (doubled + following) % modulus
    return a
