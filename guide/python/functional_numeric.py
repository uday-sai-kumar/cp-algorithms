from math import gcd, lcm
from random import Random
from statistics import fmean, median

values = [8, 2, 6, 4]
rng = Random(42)
sample = rng.sample(values, 3)
draw = rng.randint(1, 6)
print(f"gcd={gcd(12, 18)}")
print(f"lcm={lcm(12, 18)}")
print(f"mean={fmean(values):.1f}")
print(f"median={median(values):.1f}")
print(f"sample_size={len(sample)}")
print(f"in_range={'yes' if 1 <= draw <= 6 else 'no'}")
