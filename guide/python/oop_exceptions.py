from collections.abc import Iterator
from contextlib import contextmanager


@contextmanager
def session() -> Iterator[None]:
    print("enter")
    try:
        yield
    finally:
        print("exit")


def divide(numerator: int, denominator: int) -> int:
    if denominator == 0:
        raise ValueError("zero denominator")
    if numerator < 0 or denominator < 0:
        raise ValueError("expected nonnegative inputs")
    return numerator // denominator


def main() -> None:
    try:
        with session():
            divide(12, 0)
    except ValueError as error:
        print("caught", error)
    print("continue")


if __name__ == "__main__":
    main()
