"""Newton iteration, bracketed bisection, and composite Simpson integration."""

from collections.abc import Callable
from math import copysign, fsum, isfinite


def newton_root(
    f: Callable[[float], float], derivative: Callable[[float], float], x: float,
    tolerance: float = 1e-10, steps: int = 50,
) -> float | None:
    if not isfinite(x) or not isfinite(tolerance) or tolerance <= 0 or steps < 0:
        raise ValueError("invalid initial estimate, tolerance or iteration count")
    while True:
        value = f(x)
        if not isfinite(value):
            return None
        if abs(value) <= tolerance:
            return x
        if steps == 0:
            return None
        slope = derivative(x)
        if not isfinite(slope) or slope == 0:
            return None
        updated = x - value / slope
        if not isfinite(updated) or updated == x:
            return None
        x = updated
        steps -= 1


def bisect_root(
    f: Callable[[float], float], left: float, right: float, steps: int = 80
) -> float:
    if not isfinite(left) or not isfinite(right) or left > right or steps < 0:
        raise ValueError("invalid interval or iteration count")
    initial_left, initial_right = f(left), f(right)
    if not isfinite(initial_left) or not isfinite(initial_right):
        raise ValueError("nonfinite function evaluation")
    if initial_left == 0:
        return left
    if initial_right == 0:
        return right
    sign = copysign(1, initial_left)
    if sign == copysign(1, initial_right):
        raise ValueError("root must be bracketed by opposite signs")
    for _ in range(steps):
        mid = left * 0.5 + right * 0.5
        if mid == left or mid == right:
            break
        value = f(mid)
        if not isfinite(value):
            raise ValueError("nonfinite function evaluation")
        if value == 0:
            return mid
        if copysign(1, value) == sign:
            left = mid
        else:
            right = mid
    return left * 0.5 + right * 0.5


def simpson_integral(
    f: Callable[[float], float], left: float, right: float, panels: int
) -> float:
    if not isfinite(left) or not isfinite(right) or panels <= 0 or panels % 2:
        raise ValueError("need finite endpoints and a positive even panel count")
    if left == right:
        return 0.0

    def weighted_samples():
        yield f(left)
        for i in range(1, panels):
            fraction = i / panels
            x = left * (1 - fraction) + right * fraction
            yield (4 if i % 2 else 2) * f(x)
        yield f(right)

    width = right / panels - left / panels
    result = width / 3 * fsum(weighted_samples())
    if not isfinite(result):
        raise ValueError("nonfinite integral")
    return result
