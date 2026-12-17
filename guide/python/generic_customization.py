from collections.abc import Callable
from functools import wraps
from typing import ParamSpec, TypeVar

P = ParamSpec("P")
R = TypeVar("R")


def count_calls(function: Callable[P, R]) -> Callable[P, R]:
    calls = 0

    @wraps(function)
    def wrapped(*args: P.args, **kwargs: P.kwargs) -> R:
        nonlocal calls
        calls += 1
        print(f"call {calls}")
        return function(*args, **kwargs)

    return wrapped


@count_calls
def scale(value: int, factor: int) -> int:
    return value * factor


def main() -> None:
    first = scale(3, 4)
    second = scale(2, factor=5)
    print("results", first, second)


if __name__ == "__main__":
    main()
