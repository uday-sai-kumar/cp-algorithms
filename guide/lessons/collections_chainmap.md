## Search live mappings by priority

`ChainMap(overrides, defaults)` searches from left to right. The first mapping containing the key supplies the value. All input mappings remain reachable through the public `maps` list, so changes in either direction remain visible. Calling `ChainMap()` supplies a single empty dictionary. Keep `maps` nonempty if editing its contents directly. Iteration produces unique keys by scanning the mappings from last to first, which matches the order from starting with the last mapping and updating toward the first. Lookup precedence remains first to last. A lookup may probe every layer. Computing the length or iterating must collect distinct keys across layers. [Python ChainMap](https://docs.python.org/3.10/library/collections.html#collections.ChainMap)

## Writes and nested scopes

Assignment, deletion, `clear`, `pop` and `popitem` operate on the first mapping. If a key exists only in a deeper layer, deletion through the chain raises `KeyError`. Deleting an override reveals the inherited value. `new_child()` returns a chain with a new first mapping. Supply a mapping explicitly to use it as that child layer. `.parents` returns a chain that omits the first mapping. These operations reuse lower layers, allowing updated defaults to remain visible. Union operators are available from Python 3.9. Materialize `dict(chain)` for a separate mapping of the current effective keys and values. Referenced values are still shared.

Python's regular dictionaries can also merge layers with `defaults | overrides`, which eagerly creates a merged dictionary. C++ can recreate live lookup with an ordered sequence of references to maps, probing each using `find`. Check the number of layers when performance matters. For very frequent reads with infrequent changes, a deliberate flattened snapshot minimizes per-read work. [Python dictionary operators](https://docs.python.org/3.10/library/stdtypes.html#mapping-types-dict)

<!-- example -->

## Exercise and answer

With `ChainMap({}, {'mode': 'safe'})`, predict `del chain['mode']` and `chain['mode'] = 'fast'`. The deletion raises `KeyError` because the first mapping lacks `mode`. The assignment adds an override to the first mapping, so subsequent reads return `'fast'` while the fallback stays `'safe'`.
