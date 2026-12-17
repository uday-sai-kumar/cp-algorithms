## Choose the contract to test

A unit test invokes a small part of the program and checks an observable guarantee. For a clamp function, decide the value for inputs below, inside, and above the interval, and the error for a reversed interval. State the safety property as well. For every valid interval, the result lies inside it, and clamping the result again returns the same value.

A useful test has a clear arrangement of input, one call, and a specific assertion. Table-driven inputs cover similar cases without repeated code. Use named tests or subtests so a failure reveals which case matters. Unit tests check small components. Integration tests exercise interactions such as a reader feeding a parser. An end-to-end check runs the program under its actual entry point and compares its externally observable behavior.

## How failure is reported

Python's `unittest.TestCase` has methods such as `assertEqual`, `assertRaises`, and `assertAlmostEqual`. Discovery can run tests from a directory.

```sh
python3 -m unittest discover -s tests
```

`subTest` reports the case that failed inside a shared parameter loop. `assertRaises` checks the expected exception type at the point of call. Match the message too only if its wording is part of the API. Use explicit tolerances for floating-point computations. For large-scale property testing, a generator can systematically exercise varied data and shrink counterexamples.

In C++, a simple test executable can write a diagnostic to standard error and return nonzero. Build test harnesses such as CTest run an executable and observe its exit status. Larger projects may use a testing framework. The C++ `assert` macro can be disabled when `NDEBUG` is defined. Python can remove `assert` statements in optimized mode. Use assertions to express programmer invariants and explicit errors to validate input or guarantee that CI detects a test failure in every configuration.

## Keep the feedback loop short

- Test edge cases intentionally, including limits and invalid parameter orders.
- Give tests their own temporary data and resources so each can run independently of test order and current directory.
- Test public behavior. A refactor that preserves the contract should need few test changes.
- When a regression comes from an input file or a known judge case, record a minimal reproducible fixture.
- Compile C++ tests with warnings and use sanitizers where supported. A passing numerical comparison can still coexist with a lifetime or undefined-behavior defect.
- For an optimization, add [differential tests](differential_tests.html) that compare against a direct oracle. [Python unittest](https://docs.python.org/3/library/unittest.html) · [C++ assert](https://en.cppreference.com/w/cpp/error/assert.html)

The runnable programs test the same four return values and one error case. Python uses a standard runner with its transcript captured so that the example emits the same short success label as C++. A failed run prints its diagnostic and returns a failing status.

<!-- example -->

## Practice

1. Add a case where the low and high bounds are equal.
2. Which assertion catches a reversed interval and why should it be a separate test?

**Answers.** With `low = high = 4`, every input should return 4. A C++ test can catch the expected `std::invalid_argument` and Python can use `assertRaises(ValueError)`. The failure contract is distinct from the normal output.
