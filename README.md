# Pro I Scrypt

**A programming language and compiler platform — not an IDE.**

Pro I Scrypt is an early-stage compiler project with a C17 lexer/bootstrap, Zig compiler utilities and a first x86-64 machine-code encoding primitive, Ada semantic rules, and Blood/Rattle architecture references.

## Compiler components
- C17: portable lexer and command-line bootstrap.
- Zig: source spans, typed-IR foundations, x86-64 byte encoding and HEX output.
- Ada: identifier validation and initial type-compatibility rules.
- x86-64: target instruction encoding and ABI primitives.
- Blood: long-term self-hosting and compiler-pass architecture reference.
- Rattle: contract-oriented IR and invariant research reference.

The current codegen primitive handles only a signed 32-bit constant-return function. It is not yet a complete source-to-executable compiler; parser, general typed IR, full semantic integration, object emission and linking remain future stages.

## Build C and assembly
    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure

## Test Zig modules (Zig 0.13.0)
    zig test tools/zig/source_span.zig
    zig test tools/zig/ir.zig

## Test Ada modules (GNAT)
    gnatmake -gnat2022 -Icompiler/ada -o test_identifier_check compiler/ada/test_identifier_check.adb
    ./test_identifier_check
    gnatmake -gnat2022 -Icompiler/ada -o test_type_rules compiler/ada/test_type_rules.adb
    ./test_type_rules

See compiler/README.md for component boundaries and the roadmap.
