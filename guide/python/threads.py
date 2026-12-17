from threading import Lock, Thread


def main() -> None:
    lock = Lock()
    total = 0

    def deposit() -> None:
        nonlocal total
        for _ in range(51):
            with lock:
                total += 1

    workers = [Thread(target=deposit) for _ in range(2)]
    for worker in workers:
        worker.start()
    for worker in workers:
        worker.join()
    print(f"total={total}")


if __name__ == "__main__":
    main()
