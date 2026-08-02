# DSA C++

Small, well-tested C++ implementations and command-line exercises for learning data structures and algorithms.

## Current Exercise: Bracket Validator

The `bracket_check` executable validates balanced `()`, `[]`, and `{}` pairs in text. It handles nested expressions and intentionally ignores brackets inside single-quoted or double-quoted strings, including escaped quote characters.

## Build and Test

Requirements: CMake 3.20+ and a C++17 compiler.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Run

```bash
echo 'service = { ports: [80, 443] }' | ./build/bracket_check
echo 'service = { ports: [80, 443]' | ./build/bracket_check
```

## Design Notes

- Validation is implemented as a header-only function to keep the exercise easy to inspect and test.
- The algorithm is linear in the input length: time `O(n)`, additional space `O(n)` in the worst case.
- The result reports the zero-based position and expected closing delimiter when input is invalid.

## Repository Rules

Keep implementations small, explain complexity, add tests for boundaries and invalid input, and avoid hiding algorithmic behavior behind unnecessary abstractions.

## License

MIT. See [LICENSE](LICENSE).
