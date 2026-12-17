from collections import UserDict, UserList, UserString

class Scores(UserDict):
    def __setitem__(self, name, value):
        if value < 0:
            raise ValueError("negative score")
        super().__setitem__(name, value)

scores = Scores(oak=6)
rejected = False
try:
    scores["oak"] = -1
except ValueError:
    rejected = True
original = [4, 8]
wrapped = UserList(original)
wrapped.append(9)
label = UserString("  oak  ").strip().upper()
print(f"score={scores['oak']}")
print(f"rejected={'yes' if rejected else 'no'}")
print(f"original_count={len(original)}")
print(f"wrapped_count={len(wrapped)}")
print(f"label={label}")
