from io import StringIO


def main() -> None:
    with StringIO("3 4\n5\n") as source, StringIO() as output:
        count = 0
        total = 0
        for line in source:
            for token in line.split():
                total += int(token)
                count += 1
        output.write(f"count={count}\nsum={total}\n")
        print(output.getvalue(), end="")


if __name__ == "__main__":
    main()
