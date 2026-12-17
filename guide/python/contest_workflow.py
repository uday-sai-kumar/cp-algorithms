from itertools import accumulate


if __name__ == "__main__":
    values = [10, 2, -1, 4, -2]
    prefix = list(accumulate(values, initial=0))
    left, right = 1, 4
    print(prefix[right] - prefix[left])
