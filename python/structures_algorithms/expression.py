"""Evaluate integer expressions using an explicit operand and operator stack."""

_MIN = -(1 << 63)
_MAX = (1 << 63) - 1
_PRECEDENCE = {"+": 1, "-": 1, "*": 2, "/": 2, "p": 3, "n": 3}


def _checked(value: int) -> int:
    if not _MIN <= value <= _MAX:
        raise OverflowError("integer exceeds signed 64 bits")
    return value


def _binary(left: int, right: int, op: str) -> int:
    if op == "+":
        return _checked(left + right)
    if op == "-":
        return _checked(left - right)
    if op == "*":
        return _checked(left * right)
    if right == 0:
        raise ZeroDivisionError("division by zero")
    quotient = abs(left) // abs(right)
    return _checked(-quotient if (left < 0) != (right < 0) else quotient)


def evaluate_expression(text: str) -> int:
    """Use truncation toward zero for division; literals and results fit int64."""
    values: list[int] = []
    operators: list[str] = []

    def reduce() -> None:
        op = operators.pop()
        if op == "n":
            values[-1] = _checked(-values[-1])
        elif op != "p":
            right = values.pop()
            values[-1] = _binary(values[-1], right, op)

    need_operand = True
    i = 0
    while i < len(text):
        char = text[i]
        if char in " \t\n\r\f\v":
            i += 1
            continue
        if need_operand and "0" <= char <= "9":
            literal = 0
            while i < len(text) and "0" <= text[i] <= "9":
                literal = _checked(literal * 10 + ord(text[i]) - ord("0"))
                i += 1
            values.append(literal)
            need_operand = False
            continue
        i += 1
        if need_operand and char == "(":
            operators.append(char)
        elif need_operand and char in "+-":
            operators.append("p" if char == "+" else "n")
        elif not need_operand and char == ")":
            while operators and operators[-1] != "(":
                reduce()
            if not operators:
                raise ValueError("unmatched closing parenthesis")
            operators.pop()
        elif not need_operand and char in "+-*/":
            while (operators and operators[-1] != "("
                   and _PRECEDENCE[operators[-1]] >= _PRECEDENCE[char]):
                reduce()
            operators.append(char)
            need_operand = True
        else:
            raise ValueError("unexpected expression token")
    if need_operand:
        raise ValueError("missing operand")
    while operators:
        if operators[-1] == "(":
            raise ValueError("unmatched opening parenthesis")
        reduce()
    return values[0]
