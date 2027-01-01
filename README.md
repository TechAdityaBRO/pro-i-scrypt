# Pro I Scrypt

**A programming language and compiler platform — not an IDE.**

Pro I Scrypt is an early-stage compiler project. It contains a C17 lexer and token-inspection tool, with initial Zig, Ada, and x86-64 assembly compiler-support modules. Blood is being studied as an architectural reference for a future self-hosted compiler.

## Language responsibilities

- C17: portable lexer and bootstrap command-line tool.
- Zig: checked low-level compiler utilities and source-span handling.
- Ada: semantic-analysis support and validation.
- x86-64 assembly: isolated target-specific backend primitives.
- Blood: planned self-hosted compiler pipeline; not yet implemented.
- CPython: optional embedded Python runtime for executing `.py` scripts; this is not Python-to-Pro-I-Scrypt compilation.

These are foundations, not a claim that Pro I Scrypt can already compile complete programs into executables.

## Build C and assembly

    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure

## Test Zig utilities (Zig 0.13.0)

    zig test tools/zig/source_span.zig

## Test Ada semantic support (GNAT)

    gnatmake -gnat2022 -Icompiler/ada -o test_identifier_check compiler/ada/test_identifier_check.adb
    ./test_identifier_check

## Inspect tokens

    ./build/proisc --tokens example.pro

See compiler/README.md for component boundaries and the roadmap.
