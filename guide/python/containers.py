from collections import Counter, deque
from heapq import heapify


def main() -> None:
    words = ["red", "blue", "red", "green"]
    counts = Counter(words)
    distinct = set(words)
    work = deque([6, 9])
    work.appendleft(3)
    first = work.popleft()

    smallest = list(work)
    heapify(smallest)
    print(counts["red"], len(distinct))
    print(first, smallest[0])


if __name__ == "__main__":
    main()
