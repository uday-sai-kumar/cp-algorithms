def append_copy(values: list[int], value: int = 7) -> list[int]:
    copied = values.copy()
    copied.append(value)
    return copied


def append_in_place(values: list[int], value: int) -> None:
    values.append(value)


def bounds(values: list[int]) -> tuple[int, int]:
    return min(values), max(values)


def main() -> None:
    original = [2, 5]
    copied = append_copy(original)
    append_in_place(original, 11)

    low, high = bounds(copied)
    print("original last", original[-1])
    print("copy last", copied[-1])
    print("copy bounds", low, high)


if __name__ == "__main__":
    main()
