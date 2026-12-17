import sys


def solve() -> None:
    tokens = iter(map(int, sys.stdin.buffer.read().split()))
    cases = next(tokens, 0)
    output = []
    for _ in range(cases):
        count = next(tokens)
        total = sum(next(tokens) for _ in range(count))
        output.append(str(total))
    if output:
        sys.stdout.write("\n".join(output) + "\n")


if __name__ == "__main__":
    solve()
