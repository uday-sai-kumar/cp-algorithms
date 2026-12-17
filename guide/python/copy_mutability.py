def main() -> None:
    grid = [[1, 2], [3, 4]]
    first_row = grid[0]
    independent = [row.copy() for row in grid]
    first_row[1] = 9

    print("original row", *grid[0])
    print("copy row", *independent[0])
    print("other row", *grid[1])


if __name__ == "__main__":
    main()
