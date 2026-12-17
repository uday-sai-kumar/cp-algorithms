1. `ordinary` is constructed as a `Notice` whose private string is `Door open`. `urgent` is an `UrgentNotice` whose initializer passes the same text to its `Notice` base.
2. The first `print_notice` binds `const Notice&` to `ordinary`. The virtual call resolves to `Notice::render()` and prints `Door open`.
3. The second `print_notice` binds the same reference type to the base subobject of `urgent`. The complete object is still an `UrgentNotice`, so the virtual call selects its override.
4. Inside the override, the qualified `Notice::render()` call supplies `Door open`. The override prepends `URGENT ` and `print_notice` prints `URGENT Door open`.

<!-- python -->

1. `Notice("Door open")` stores the string in `_text`. `print_notice` calls that object's `render()` and prints `Door open`.
2. `UrgentNotice("Door open")` uses the inherited `Notice.__init__`. The same field is initialized on the new urgent instance.
3. For the urgent instance, method lookup finds `UrgentNotice.render`. Its `super().render()` reaches `Notice.render` through the method resolution order and reads the instance's `_text`.
4. The override adds `URGENT ` to that result. The second call to `print_notice` prints `URGENT Door open`.
