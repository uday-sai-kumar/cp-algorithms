from collections import defaultdict

bins = defaultdict(list)
print(f"before={'absent' if bins.get('north') is None else 'present'}")
for key, value in [("east", 5), ("west", 3), ("east", 7)]:
    bins[key].append(value)
print("east=" + ",".join(map(str, bins["east"])))
print(f"west={bins['west'][0]}")
print(f"created={len(bins['north'])}")
print(f"keys={len(bins)}")
