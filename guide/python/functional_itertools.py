from itertools import accumulate, combinations, groupby

runs = [sum(1 for _ in group) for _, group in groupby("aabaa")]
print("runs=" + ",".join(map(str, runs)))
print("prefix=" + ",".join(map(str, accumulate([2, 3, 4]))))
print("pairs=" + ",".join("".join(pair) for pair in combinations("abc", 2)))
