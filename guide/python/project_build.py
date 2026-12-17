def triangular(n: int) -> int:
    return n * (n + 1) // 2


if __name__ == "__main__":
    assert triangular(0) == 0
    assert triangular(5) == 15
    print(f"triangular={triangular(5)}")
