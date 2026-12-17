from collections import ChainMap

defaults = {"theme": "light"}
config = ChainMap({}, defaults)
print(f"inherited={config['theme']}")
config["theme"] = "dark"
print(f"overridden={config['theme']}")
child = config.new_child({"theme": "night"})
print(f"scoped={child['theme']}")
print(f"parent={child.parents['theme']}")
del config["theme"]
print(f"fallback={config['theme']}")
