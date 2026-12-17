1. Place `theme: light` in `defaults` and leave `overrides` empty. Looking up `theme` with the order `[overrides, defaults]` reaches the second map and prints `inherited=light`.
2. Set `theme: dark` in `overrides`. The same lookup now succeeds in the first map and prints `overridden=dark`.
3. Search `[child, overrides, defaults]` with `theme: night` in `child`. The first map supplies `scoped=night`.
4. Search `[overrides, defaults]` again without using the child layer. The first map supplies `parent=dark`.
5. Erase `theme` from `overrides`. The lookup reaches `defaults` again and prints `fallback=light`.

<!-- python -->

1. Build `ChainMap({}, {"theme": "light"})`. Its empty first mapping misses, so the default layer supplies `inherited=light`.
2. Assign `config['theme'] = 'dark'`, which writes only to the first mapping. Reading that override prints `overridden=dark`.
3. `new_child` inserts `{"theme": "night"}` as a new first lookup layer. Reading through the child prints `scoped=night`.
4. `child.parents` skips the `night` layer and searches the original override first, printing `parent=dark`.
5. Delete `theme` through `config` to remove the override. The original default is still present, so print `fallback=light`.
