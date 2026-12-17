from collections import namedtuple

Result = namedtuple("Result", "name score", defaults=[0])
original = Result._make(["oak", 8])
name, score = original
fallback = Result("ash")
updated = original._replace(score=11)
print(f"original={name},{score}")
print(f"default={fallback.score}")
print(f"replaced={updated.name},{updated.score}")
print("fields=" + ",".join(original._asdict()))
