from collections.abc import Iterable


def total(values: Iterable[int]) -> int:
    return sum(values)


def main() -> None:
    print(f"total={total([3, 4, 5])}")


if __name__ == "__main__":
    main()
