from collections import OrderedDict

values = OrderedDict([("alpha", 1), ("beta", 2), ("gamma", 3)])
values.move_to_end("alpha")
values.move_to_end("gamma", last=False)
key, value = values.popitem()
reverse_order = OrderedDict(reversed(values.items()))
print(f"removed={key}:{value}")
print("remaining=" + ",".join(values))
print(f"same_order={'yes' if values == reverse_order else 'no'}")
print(f"same_mapping={'yes' if values == dict(reverse_order) else 'no'}")
