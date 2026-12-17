"""Fibonacci by fast doubling."""


# docs:begin fibonacci-doubling-iterative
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
# docs:end fibonacci-doubling-iterative


# docs:begin fibonacci-doubling-recursive
def fibonacci_mod_recursive(n: int, modulus: int) -> int:
    if n < 0 or modulus <= 0:
        raise ValueError("need nonnegative index and positive modulus")

    def pair(index: int) -> tuple[int, int]:
        if index == 0:
            return 0, 1 % modulus
        a, b = pair(index // 2)
        doubled = a * (2 * b - a) % modulus
        following = (a * a + b * b) % modulus
        if index & 1:
            return following, (doubled + following) % modulus
        return doubled, following

    return pair(n)[0]
# docs:end fibonacci-doubling-recursive
