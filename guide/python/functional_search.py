from bisect import bisect_left, bisect_right
from operator import itemgetter

score = itemgetter(0)
data = sorted([(7, "oak"), (3, "pear"), (7, "ash"), (9, "plum")], key=score)
print("order=" + ",".join(name for _, name in data))
print(f"lower_7={bisect_left(data, 7, key=score)}")
print(f"upper_7={bisect_right(data, 7, key=score)}")
index = bisect_left(data, 8, key=score)
found = index < len(data) and score(data[index]) == 8
print(f"found_8={'yes' if found else 'no'}")
