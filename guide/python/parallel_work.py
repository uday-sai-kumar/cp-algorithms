from concurrent.futures import ThreadPoolExecutor


def sum_squares(start: int, stop: int) -> int:
    return sum(i * i for i in range(start, stop))


if __name__ == "__main__":
    with ThreadPoolExecutor(max_workers=1) as pool:
        worker = pool.submit(sum_squares, 1, 5)
        other = sum_squares(5, 9)
        print(f"sum of squares={worker.result() + other}")
