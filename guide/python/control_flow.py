def result_name(code: int) -> str:
    match code:
        case 200 | 204:
            return "success"
        case 404:
            return "missing"
        case _:
            return "other"


def main() -> None:
    codes = [200, 404, 500, 204]
    for code in codes:
        print(code, result_name(code))

    total = 0
    for i in range(1, 8):
        if i % 2 == 0:
            continue
        total += i
        if total >= 9:
            break
    print("odd sum", total)


if __name__ == "__main__":
    main()
