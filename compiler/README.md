# Compiler architecture

Pro I Scrypt is a staged, multi-language compiler project. Each language has a bounded responsibility and communicates through documented data structures rather than duplicated compiler logic.

| Language | Responsibility | Status |
| --- | --- | --- |
| C17 | Portable lexer and command-line bootstrap | Implemented |
| Rust | Validated source spans and structured diagnostics | Initial tested compiler-core crate |
| Zig | Checked source spans, first typed-IR/code-emission primitives and HEX rendering | Initial tested modules |
| Ada | Identifier validation and basic type-compatibility rules | Initial tested modules |
| Mojo | Checked i32 constant-folding arithmetic | Prototype; optional local test |
| x86-64 assembly | Target-specific ABI primitives and instruction-set target | Initial smoke test; Zig emits a tiny x86-64 function body |
| Blood | Long-term self-hosted compiler implementation and pass architecture | Licensed reference snapshot; not yet integrated |
| Rattle | Contract-oriented IR/type-system research reference | Licensed reference snapshot; not yet integrated |

## Pipeline direction

Pro I Scrypt source -> C bootstrap lexer -> Rust source-location/diagnostic core -> Zig parser/typed IR -> Ada semantic rules -> Mojo numeric-folding experiments -> Blood-inspired compiler passes -> x86-64 code generation -> HEX inspection -> object/link stage.

This is a staged target architecture, not a claim that the complete pipeline is already wired end-to-end. The current Zig codegen primitive emits only a function returning one signed 32-bit constant (mov eax, imm32; ret). It does not yet parse source, link an executable, or implement general arithmetic. The Rust crate provides reusable source-span and diagnostic primitives. The Mojo module demonstrates checked i32 constant folding but is not yet connected to Rust, Zig, or the executable compiler.

## Rust core

The dependency-free crate in compiler/rust defines validated half-open byte spans and structured diagnostics. Spans are checked against the source byte length at construction, and diagnostics carry severity, code, message, and an optional span. Run its formatting, tests, and lint checks using the commands in the root README.

## Mojo prototype

The tools/mojo module widens i32 operands to i64 before add/subtract/multiply and separately checks whether the result fits in signed i32. This is a correctness-first prototype, not yet a performance claim or a production optimizer pass. Run it with a current Mojo SDK using:

    mojo run tools/mojo/constant_fold.mojo

## Blood and Rattle

Blood informs the long-term self-hosting and compiler-pass architecture. Rattle informs contract-oriented reasoning and explicit IR invariants. The small upstream snapshots and required license/notice files are in vendor/; they are references, not build dependencies. No upstream source is compiled as part of Pro I Scrypt.

## Correctness principles

- Check source offsets and size arithmetic before use.
- Represent source spans as half-open ranges: [start, end).
- Reject invalid IR operands and unsupported operations.
- Keep target-specific assembly behind a documented ABI.
- Preserve upstream copyright/license notices.
- Do not claim native executable generation or self-hosting until end-to-end tests prove it.

## Current Zig codegen primitive

Run: zig test tools/zig/ir.zig

The tested primitive encodes a signed 32-bit return value into x86-64 bytes and renders a deterministic uppercase HEX dump. Example for 42: B8 2A 00 00 00 C3.

This is a machine-code encoding test, not yet a complete compiler command.
