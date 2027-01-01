# Pro I Scrypt

**A programming language and compiler platform — not an IDE.**

Pro I Scrypt is at the beginning of its implementation. This first milestone establishes a portable C17 compiler foundation: a source lexer, a command-line token inspection tool, automated tests, and CI.

## Current status

- [x] C17 project and CMake build
- [x] Lexer for identifiers, integer literals, strings, keywords, punctuation, and operators
- [x] `//` line comments and source line/column tracking
- [x] Diagnostics for invalid characters and unterminated strings
- [x] Lexer unit tests and GitHub Actions CI
- [ ] Parser and syntax tree
- [ ] Type checker and semantic analysis
- [ ] Intermediate representation
- [ ] Code generation and runtime

This is an early development build. It is not yet a complete programming language and does not compile programs into executable binaries.

## Build

Requirements: a C17 compiler and CMake 3.16 or newer.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Inspect tokens

Create a source file such as:

```text
let answer = 42;

fn greet(name) -> true {
    return "hello";
}
```

Run:

```sh
./build/proisc --tokens example.pro
```

On Windows, run `proisc.exe` from the build directory.

## Project milestones

1. Lexer and diagnostics
2. Parser and syntax tree
3. Semantic analysis and type checking
4. Intermediate representation
5. Native code generation and runtime

The syntax is intentionally small at this stage and may evolve as the parser and language specification are developed.

## License

See [LICENSE](LICENSE).
