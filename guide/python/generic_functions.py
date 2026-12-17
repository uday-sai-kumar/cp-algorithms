from typing import TypeVar

T = TypeVar("T")


def repeat_value(value: T, count: int) -> list[T]:
    if count < 0:
        raise ValueError("negative count")
    return [value] * count


def main() -> None:
    counts = repeat_value(7, 3)
    labels = repeat_value("go", 2)
    print(f"{len(counts)} x {counts[0]}")
    print(f"{len(labels)} x {labels[0]}")


if __name__ == "__main__":
    main()
