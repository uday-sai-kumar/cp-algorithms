"""Balanced ternary with digit T representing minus one."""


def to_balanced_ternary(value: int) -> str:
    if value == 0:
        return "0"
    digits = []
    while value:
        value, digit = divmod(value, 3)
        if digit == 2:
            digits.append("T")
            value += 1
        else:
            digits.append(str(digit))
    return "".join(reversed(digits))


def from_balanced_ternary(digits: str) -> int:
    if not digits:
        raise ValueError("empty balanced ternary input")
    value = 0
    for ch in digits:
        if ch not in "T01":
            raise ValueError("bad digit")
        value = 3 * value + (-1 if ch == "T" else int(ch))
    return value
