if __name__ == "__main__":
    n = 100
    linear = 0
    quadratic = 0
    for i in range(n):
        linear += 1
        for _ in range(i + 1, n):
            quadratic += 1
    print(f"linear={linear}")
    print(f"quadratic={quadratic}")
