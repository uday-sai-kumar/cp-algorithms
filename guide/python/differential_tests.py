def brute_pairs(values: list[int], target: int) -> int:
    pairs = 0
    for i, value in enumerate(values):
        for j in range(i + 1, len(values)):
            pairs += value + values[j] == target
    return pairs


def fast_pairs(values: list[int], target: int) -> int:
    seen: dict[int, int] = {}
    pairs = 0
    for value in values:
        pairs += seen.get(target - value, 0)
        seen[value] = seen.get(value, 0) + 1
    return pairs


def check(values: list[int], target: int) -> None:
    expected = brute_pairs(values, target)
    actual = fast_pairs(values, target)
    if actual != expected:
        raise AssertionError(
            f"target={target} expected={expected} actual={actual} values={values}"
        )


def main() -> None:
    check([], 0)
    check([1, 1, 1], 2)
    check([-2, 0, 2, 2], 0)

    state = 42

    def sample() -> int:
        nonlocal state
        state = (1664525 * state + 1013904223) % (1 << 32)
        return state >> 16

    trials = 300
    for _ in range(trials):
        values = [sample() % 11 - 5 for _ in range(sample() % 16)]
        target = sample() % 21 - 10
        check(values, target)
    print(f"matched={trials + 3}")


if __name__ == "__main__":
    main()
