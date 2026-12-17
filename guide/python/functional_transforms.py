from functools import partial, reduce
from operator import add, sub

shift = partial(add, 3)
result = list(map(shift, filter(lambda x: x % 2 == 0 or x == 5, [1, 2, 3, 5])))
print("mapped=" + ",".join(map(str, result)))
print(f"sum={sum(result)}")
print(f"fold={reduce(sub, [5, 3], 20)}")
