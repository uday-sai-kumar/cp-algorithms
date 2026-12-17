from typing import Final


def squares(size: int) -> tuple[int, ...]:
    return tuple(value * value for value in range(size))


TABLE: Final = squares(6)


def main() -> None:
    position = 3 + 1
    assert TABLE[position] == 16
    query = 5
    print(f"table[4]={TABLE[position]}")
    print(f"table[5]={TABLE[query]}")


if __name__ == "__main__":
    main()
