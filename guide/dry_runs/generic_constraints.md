1. The compile-time assertions verify that `Parcel` and `Invoice` satisfy `Labelled` because each has a const-callable `label()` returning exactly `std::string`. `int` fails the requirement.
2. `describe(Parcel{})` deduces the constrained argument type `Parcel` and binds the temporary to the function's const reference.
3. The parcel label returns `parcel` at runtime. `describe` adds brackets, so the first line is `[parcel]`.
4. `Invoice{8}` initializes `number` to 8. The `Invoice` instantiation of `describe` calls its label method to obtain `invoice 8`, then wraps it and prints `[invoice 8]`.

<!-- python -->

1. `Labelled` describes the required `label()` method for static type checking. `Parcel` and `Invoice` have the method without inheriting from the protocol.
2. `describe(Parcel())` receives the new parcel object. At runtime, `item.label()` finds `Parcel.label` and returns `parcel`.
3. `describe` adds brackets and the first call to `print` emits `[parcel]`.
4. `Invoice(8)` stores 8 as `_number`. This call to `describe` finds `Invoice.label`, wraps the returned `invoice 8` in brackets, and prints `[invoice 8]`.
