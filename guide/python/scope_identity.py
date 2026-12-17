from collections.abc import Callable


def make_counter() -> Callable[[], int]:
    count = 0

    def advance() -> int:
        nonlocal count
        count += 1
        return count

    return advance


def main() -> None:
    values = [3]
    alias = values
    separate = values.copy()
    print("same value", "true" if values == separate else "false")
    print("same object", "true" if alias is values else "false")
    alias[0] = 8
    print("after edit", values[0], separate[0])

    a, b = make_counter(), make_counter()
    print("counters", a(), a(), b())


if __name__ == "__main__":
    main()
