def choose_score(score: int | None, fallback: int) -> int:
    return fallback if score is None else score


def main() -> None:
    rounds = 0
    missing: int | None = None
    zero = 0
    earned = 7

    print("rounds", rounds)
    print("missing", choose_score(missing, 12))
    print("zero", choose_score(zero, 12))
    print("earned", choose_score(earned, 12))


if __name__ == "__main__":
    main()
