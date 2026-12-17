import csv
from io import StringIO


def main() -> None:
    with StringIO('"Ada, A.",7\n"Grace",5\n', newline="") as source:
        for row in csv.reader(source, strict=True):
            if len(row) != 2:
                raise ValueError("expected a name and score")
            name, score = row
            print(f"{name}:{int(score)}")


if __name__ == "__main__":
    main()
