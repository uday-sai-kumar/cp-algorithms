counts = {"beta": 2, "alpha": 5}
counts.setdefault("alpha", 99)
counts["gamma"] = 7
print(f"found={counts['alpha']}")
print(f"missing={counts.get('delta', -1)}")
print(f"size={len(counts)}")
print("keys=" + ",".join(sorted(counts)))
