1. Constructing `Job` starts with a single shared `Common` virtual base. The most-derived constructor initializes its text to `job`.
2. The direct base constructors run in declaration order, `Checked` then `Logged`. Their own `Common(...)` initializers do not initialize the shared base during this construction.
3. `Job` now calls `check()` on the completed `Checked` base. That appends `+check` to the shared text, yielding `job+check`.
4. `log()` from `Logged` appends `+log` to the same string. `main` prints `job+check+log`.

<!-- python -->

1. `Job(start="job")` uses the method resolution order `Job`, `Logged`, `Checked`, `Common`, `object`.
2. `Logged.__init__` receives `start="job"` in `kwargs` and forwards it through `super()` to `Checked.__init__`. That initializer forwards it to `Common.__init__`.
3. `Common.__init__` sets `self.text` to `job` on the one job instance.
4. On return, `Checked.__init__` appends `+check`. Then `Logged.__init__` appends `+log` to the same text.
5. The call to `print` reads that attribute and emits `job+check+log`.
