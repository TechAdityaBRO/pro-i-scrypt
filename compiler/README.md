# Compiler architecture

Pro I Scrypt is a staged, multi-language compiler project. Each language has a bounded responsibility and communicates through documented data structures rather than duplicated compiler logic.

| Language | Responsibility | Status |
| --- | --- | --- |
| C17 | Portable lexer and command-line bootstrap | Implemented |
| Zig | Checked compiler utilities, beginning with source spans | Initial module and tests |
| Ada | Semantic-analysis support, beginning with identifier validation | Initial module and test |
| x86-64 assembly | Target-specific backend primitives | Initial ABI smoke test |
| Blood | Planned self-hosted compiler implementation | Architecture study; not implemented here |

## Pipeline direction

Source -> lexer and source utilities -> parser and syntax tree -> semantic analysis -> typed IR -> Blood self-hosted compiler passes -> target backend -> object file and linker.

The boundary between C, Zig, Ada, and Blood will be refined as the parser and intermediate representation are developed. A versioned, language-neutral IR is required before compiler components exchange typed program data.

## Blood research

Blood is an architectural reference for self-hosting, explicit ownership, verification, and staged compiler passes. This project does not copy Blood source files. Future implementation will be original code based on Pro I Scrypt's own language and data-model decisions.

## Correctness principles

- Check source offsets and size arithmetic before use.
- Represent source spans as half-open ranges: [start, end).
- Never treat an embedded NUL byte as end-of-file.
- Keep target-specific assembly behind a documented ABI.
- Test each language boundary.
- Do not claim native code generation or self-hosting until end-to-end tests prove it.

## CPython runtime integration

When CMake finds Python development files, the `proisc` command links against CPython and supports:

    ./build/proisc --python path/to/script.py

This embeds and executes scripts with CPython. It is a runtime bridge, not a Python-to-Pro-I-Scrypt compiler and not a claim that Python programs are translated into native Pro I Scrypt code. CI installs `python3-dev` and runs a smoke test that verifies `sys.implementation.name == "cpython"`.

On Debian/Ubuntu, install `python3-dev` before configuring. Without development headers, the lexer and compiler foundations still build, while `--python` reports that CPython support was disabled.
