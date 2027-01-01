# Pro I Scrypt

**A programming language and compiler platform — not an IDE.**

Pro I Scrypt is an early-stage compiler project with a C17 lexer/bootstrap, Rust compiler-core primitives, Zig IR/code-emission utilities, Ada semantic rules, a Mojo constant-folding prototype, and Blood/Rattle architecture references.

## Compiler components
- C17: portable lexer and command-line bootstrap.
- Rust: validated source spans and structured diagnostics.
- Zig: initial typed-IR/code-emission primitives, x86-64 byte encoding and HEX output.
- Ada: identifier validation and initial type-compatibility rules.
- Mojo: checked signed-32-bit constant-folding prototype (not yet wired into the compiler pipeline).
- x86-64: target instruction encoding and ABI primitives.
- Blood: long-term self-hosting and compiler-pass architecture reference.
- Rattle: contract-oriented IR and invariant research reference.

The current codegen primitive handles only a signed 32-bit constant-return function. The project is not yet a complete source-to-executable compiler; a connected parser, general typed IR, full semantic integration, object emission and linking remain future stages.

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

## Test Rust compiler core
    cargo fmt --manifest-path compiler/rust/Cargo.toml -- --check
    cargo test --manifest-path compiler/rust/Cargo.toml
    cargo clippy --manifest-path compiler/rust/Cargo.toml --all-targets -- -D warnings

## Run Mojo constant-folding prototype
Install the Mojo SDK, then run:
    mojo run tools/mojo/constant_fold.mojo

Mojo is currently an optional local tool because its SDK is not yet pinned in hosted CI.

See compiler/README.md for component boundaries and the roadmap.
