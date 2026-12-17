1. Aggregate initialization creates `progress.downloaded` and `progress.verified` as separate `Percentage` values. Their constructors call `set` with 60 and 40, which both pass the range check.
2. `progress.verified.set(55)` accepts 55 and changes the verified field from 40 to 55.
3. `progress.downloaded.set(120)` throws `std::out_of_range` before storing 120. The downloaded field remains 60 and the handler prints `rejected`.
4. The two `get()` calls return 60 and 55. Streaming them with a space prints `60 55`.

<!-- python -->

1. During creation of `Progress`, Python calls `__set_name__` on the two `Percentage` descriptors. The backing names become `_downloaded` and `_verified`.
2. `Progress(60, 40)` assigns to both public attributes through their descriptors. The two `__set__` calls validate the values and write 60 and 40 to the separate backing attributes.
3. `progress.verified = 55` calls the verified descriptor again. It accepts 55 and replaces the old backing value of 40.
4. `progress.downloaded = 120` fails the validation before writing. The handler prints `rejected` and `_downloaded` stays at 60.
5. The two public reads invoke `__get__`, which fetches 60 and 55 from the backing names. `print` emits `60 55`.
