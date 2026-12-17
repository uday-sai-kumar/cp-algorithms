import re

text = "id=oak score=27"
field = re.compile(r"id=([a-z]+) score=([0-9]+)")
match = field.fullmatch(text)
print(f"valid={'yes' if match else 'no'}")
if match:
    label, score = match.groups()
    print(f"id={label}")
    print(f"score={score}")
print("censored=" + re.sub(r"[0-9]", "#", text))
print(f"rate={0.375:.3f}")
