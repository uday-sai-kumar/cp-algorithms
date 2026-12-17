from collections import Counter

shared = sorted({1, 2, 4} & {2, 4, 6})
bag = Counter([2, 2, 4])
print("shared=" + ",".join(map(str, shared)))
print(f"two_count={bag[2]}")
bag[2] -= 1
print(f"after_remove={bag[2]}")
print(f"smallest_at_least_3={min(value for value in bag if value >= 3 and bag[value])}")
