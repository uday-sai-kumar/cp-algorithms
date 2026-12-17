from collections import Counter

counts = Counter("aba")
counts.subtract("bcc")
print(f"missing={counts['x']}")
print(f"signed_total={counts.total()}")
print("positive=" + "".join((+counts).elements()))
print(f"zero_present={'yes' if 'b' in counts else 'no'}")
print(f"intersection_a={(Counter('abba') & Counter('aaac'))['a']}")
