def main() -> None:
    a, b = -7, 3
    magnitude = abs(a) // abs(b)
    quotient = -magnitude if (a < 0) != (b < 0) else magnitude
    remainder = a - b * quotient
    floor_quotient, floor_remainder = divmod(a, b)

    denominator = 0
    safe_check = denominator != 0 and 12 // denominator > 2
    print("trunc", quotient, remainder)
    print("floor", floor_quotient, floor_remainder)
    print("precedence", 2 + 3 * 4)
    print("guard", "true" if safe_check else "false")


if __name__ == "__main__":
    main()
