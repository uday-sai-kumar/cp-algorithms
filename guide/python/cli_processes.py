import argparse


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--limit", type=int, default=3)
    args = parser.parse_args()
    if args.limit < 0:
        parser.error("--limit requires a nonnegative integer")
    print(f"limit={args.limit}")


if __name__ == "__main__":
    main()
