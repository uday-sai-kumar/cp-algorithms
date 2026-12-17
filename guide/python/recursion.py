from collections.abc import Sequence


# docs:begin sum-iterative
def sum_iterative(values: Sequence[int]) -> int:
    total = 0
    for value in values:
        total += value
    return total
# docs:end sum-iterative


# docs:begin sum-recursive
def sum_divide_and_conquer(values: Sequence[int]) -> int:
    def total(start: int, stop: int) -> int:
        if start == stop:
            return 0
        if stop == start + 1:
            return values[start]
        middle = (start + stop) // 2
        return total(start, middle) + total(middle, stop)

    return total(0, len(values))
# docs:end sum-recursive


if __name__ == "__main__":
    values = [4, -3, 7, 1]
    print(sum_iterative(values))
    print(sum_divide_and_conquer(values))
