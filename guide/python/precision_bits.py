def main() -> None:
    wide = 1 << 40
    mask = 0b10110
    added = mask | (1 << 0)
    cleared = mask & ~(1 << 2)
    close = abs((0.1 + 0.2) - 0.3) < 1e-12

    print("wide", wide)
    print("masks", added, cleared)
    print("set bits", mask.bit_count())
    print("near", "true" if close else "false")


if __name__ == "__main__":
    main()
