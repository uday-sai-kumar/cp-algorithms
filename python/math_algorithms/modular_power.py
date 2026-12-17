"""Modular products and iterative or recursive binary exponentiation."""


def mul_mod(a: int, b: int, modulus: int) -> int:
    if modulus <= 0:
        raise ValueError("modulus must be positive")
    return a * b % modulus


# docs:begin modular-power-iterative
def pow_mod(base: int, exponent: int, modulus: int) -> int:
    if modulus <= 0 or exponent < 0:
        raise ValueError("need positive modulus and nonnegative exponent")
    result = 1 % modulus
    base %= modulus
    while exponent:
        if exponent & 1:
            result = result * base % modulus
        exponent >>= 1
        if exponent:
            base = base * base % modulus
    return result
# docs:end modular-power-iterative

# docs:begin modular-power-recursive
def pow_mod_recursive(base: int, exponent: int, modulus: int) -> int:
    """Recursive variant for exponents small enough for Python's stack."""
    if modulus <= 0 or exponent < 0:
        raise ValueError("need positive modulus and nonnegative exponent")

    def power(n: int) -> int:
        if n == 0:
            return 1 % modulus
        half = power(n // 2)
        square = half * half % modulus
        return square * base % modulus if n & 1 else square

    base %= modulus
    return power(exponent)
# docs:end modular-power-recursive
