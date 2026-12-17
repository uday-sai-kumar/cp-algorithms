from math import gcd


def main() -> None:
    n = 1_000_000_000
    print(n * n)
    print(-13 % 5)
    mask = 0b101101
    print(mask.bit_count())
    print(gcd(42, 56))


if __name__ == "__main__":
    main()
