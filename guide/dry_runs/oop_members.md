1. `Ticket::standard("Local")` supplies 18 as the price and forwards the label into the constructor. The resulting `Ticket` is `local`.
2. The constructors initialize `label_` before `price_` and then validate the stored values. The second construction makes `express` a const ticket with label `Express` and price 24.
3. `local.apply_discount(3)` checks `0 <= 3` and `3 <= 18`, then changes only `local.price_` from 18 to 15.
4. Each `label()` borrows the ticket's stored string and each `price()` returns its integer. The shared `Ticket::currency` is `USD` for both lines.
5. The first output line is `Local USD 15`. The second is `Express USD 24`.

<!-- python -->

1. Calling `Ticket.standard("Local")` binds `cls` to `Ticket`, so the class method calls `Ticket("Local", 18)`.
2. The local constructor checks the nonempty label and nonnegative price, then stores them on that instance. `Ticket("Express", 24)` initializes a separate ticket.
3. `local.apply_discount(3)` binds `self` to the local ticket. The static helper evaluates `0 <= 3 <= 18` as true, so the update leaves the local price at 15.
4. The `label` and `price` properties read instance attributes. `Ticket.currency` reads the shared class attribute `USD`.
5. `print` separates each line's three arguments with spaces, yielding `Local USD 15` followed by `Express USD 24`.
