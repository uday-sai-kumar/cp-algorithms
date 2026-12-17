1. `make_unique<PerUnit>()` creates a `PerUnit` with an exclusive owner. The owner converts to `std::unique_ptr<const Rate>` for the checkout parameter and moves into `rate_`. The null check succeeds.
2. The flat checkout takes ownership of a separate `Flat` object by the same conversion and move. Each checkout stores its own policy.
3. `per_unit.quote(5)` calls `charge` through the base pointer. Virtual dispatch selects `PerUnit::charge`, which multiplies 4 by 5 in `std::uint64_t` and returns 20.
4. `flat.quote(5)` dispatches to `Flat::charge`. The flat policy ignores the unit count and returns 12.
5. The program prints `per-unit quote=20` and `flat quote=12` in that order. At scope exit the virtual destructor allows cleanup through each base pointer.

<!-- python -->

1. `PerUnit()` and `Flat()` can be instantiated because both implement the abstract `charge` method. Each checkout keeps a reference to its supplied rate in `_rate`.
2. `per_unit.quote(5)` passes the nonnegative check. Looking up `charge` on `_rate` finds `PerUnit.charge`, which returns `4 * 5`, or 20.
3. The first formatted string becomes `per-unit quote=20` and is printed.
4. `flat.quote(5)` passes the same check and calls `Flat.charge`. The flat method returns 12 and the second line is `flat quote=12`.
