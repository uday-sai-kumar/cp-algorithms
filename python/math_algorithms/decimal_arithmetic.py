"""Unsigned decimal arithmetic using digit arrays instead of whole-input conversion."""


def _digits(value: str) -> str:
    if not value or any(not "0" <= ch <= "9" for ch in value):
        raise ValueError("expected a nonempty unsigned decimal string")
    return value.lstrip("0") or "0"


def decimal_add(a: str, b: str) -> str:
    a, b = _digits(a), _digits(b)
    carry = 0
    digits = []
    width = max(len(a), len(b))
    for i in range(1, width + 1):
        x = int(a[-i]) if i <= len(a) else 0
        y = int(b[-i]) if i <= len(b) else 0
        carry, digit = divmod(x + y + carry, 10)
        digits.append(str(digit))
    if carry:
        digits.append(str(carry))
    return "".join(reversed(digits))


def decimal_multiply(a: str, b: str) -> str:
    a, b = _digits(a), _digits(b)
    if a == "0" or b == "0":
        return "0"
    digits = [0] * (len(a) + len(b))
    for i, x in enumerate(map(int, reversed(a))):
        carry = 0
        for j, y in enumerate(map(int, reversed(b))):
            carry, digits[i + j] = divmod(digits[i + j] + x * y + carry, 10)
        digits[i + len(b)] = carry
    if digits[-1] == 0:
        digits.pop()
    return "".join(map(str, reversed(digits)))


def decimal_divide_small(value: str, divisor: int) -> tuple[str, int]:
    value = _digits(value)
    if divisor <= 0:
        raise ValueError("divisor must be positive")
    remainder = 0
    quotient = []
    for digit in value:
        next_digit, remainder = divmod(10 * remainder + int(digit), divisor)
        if next_digit or quotient:
            quotient.append(str(next_digit))
    return "".join(quotient) or "0", remainder
