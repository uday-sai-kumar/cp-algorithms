1. Store `alpha: 1`, `beta: 2` and `gamma: 3` in the list and build the hash index of stable list iterators.
2. Splice `alpha` to the end, giving `[beta, gamma, alpha]`. Splice `gamma` to the front, giving `[gamma, beta, alpha]`.
3. Copy the last pair, erase its index entry and pop its list node. The saved pair is `alpha: 1` and the list now has `[gamma, beta]`.
4. Build a reversed list `[beta, gamma]` and two key-ordered maps from the lists. The lists differ in order and the maps contain identical associations.
5. Use the saved pair and remaining list to print `removed=alpha:1` and `remaining=gamma,beta`. The two comparisons print `same_order=no` and `same_mapping=yes`.

<!-- python -->

1. Build the `OrderedDict` in order `[alpha, beta, gamma]`, with counts `[1, 2, 3]`.
2. Move `alpha` to the end to get `[beta, gamma, alpha]`. Move `gamma` to the first position to get `[gamma, beta, alpha]`.
3. `popitem()` removes the last pair `('alpha', 1)`. The dictionary now iterates as `[gamma, beta]`.
4. Construct `reverse_order` by walking the remaining pairs in reverse, resulting in an `OrderedDict` with order `[beta, gamma]`.
5. Print `removed=alpha:1` and `remaining=gamma,beta`. Comparing two ordered dictionaries prints `same_order=no`, while comparing against the reversed content as a plain dictionary prints `same_mapping=yes`.
