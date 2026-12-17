owner = [2, 4]
snapshot = owner[:]
owner[0] = 9
owner.append(6)
print(f"snapshot={snapshot[0]}")
print(f"owner={owner[0]}")
print(f"after_append={len(owner)}")
