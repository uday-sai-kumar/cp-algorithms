"""Validate a parenthesis string and find the next balanced string in lexical order."""


def balanced_parentheses(text: str) -> bool:
    depth = 0
    for char in text:
        if char == "(":
            depth += 1
        elif char == ")" and depth:
            depth -= 1
        else:
            return False
    return depth == 0


def next_balanced_parentheses(text: str) -> str | None:
    if not balanced_parentheses(text):
        raise ValueError("expected balanced parentheses")
    available = 0
    for i in range(len(text) - 1, -1, -1):
        if text[i] == ")":
            available += 1
            continue
        available -= 1
        if available:
            remaining = len(text) - i - 1
            opens = (remaining - (available - 1)) // 2
            return text[:i] + ")" + "(" * opens + ")" * (remaining - opens)
    return None
