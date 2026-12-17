from itertools import accumulate


def main() -> None:
    values = [3, 1, 4, 1, 5]
    squares = (value * value for value in values if value % 2 == 1)
    for square in squares:
        print(square)

    prefix = list(accumulate(values, initial=0))
    # Sum of the half-open interval [1, 4).
    print(prefix[4] - prefix[1])


if __name__ == "__main__":
    main()
