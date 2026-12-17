from bisect import bisect_left
from operator import itemgetter


def main() -> None:
    entries = [(7, "maya"), (5, "ana"), (7, "dev")]
    entries.sort(key=itemgetter(0))
    first = bisect_left(entries, 7, key=itemgetter(0))
    print(entries[first][1])
    for score, name in entries:
        print(name, score)


if __name__ == "__main__":
    main()
