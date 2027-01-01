# Pro I Scrypt

**A programming language and compiler platform — not an IDE.**

Pro I Scrypt is an early-stage compiler/runtime project. Its intended core architecture is split across Rust, Blood and Rattle, with Triton as the GPU-kernel backend.

## Core architecture targets

| Component | Target share | Primary responsibility |
| --- | ---: | --- |
| Rust core | 40% | Runtime orchestration, shared interfaces, diagnostics and backend selection |
| Blood | 30% | Front end, semantic analysis and compiler transformations |
| Rattle | 30% | Typed IR, contracts, invariants and validation |

These percentages are architecture ownership targets, not measured source-code percentages or a claim that all three layers are fully integrated. The current Blood and Rattle files in vendor/ are small licensed reference snapshots; full native integration remains work in progress. C, Zig, Ada and Assembly remain supporting/bootstrap and target-specific components.

## GPU backend

Triton is the optional GPU-kernel compiler/runtime used by Pro I Scrypt. The first kernel prototype is vector addition in `tools/triton/proisc_triton.py`. It uses a tiled launch and masked loads/stores, and falls back to ordinary PyTorch addition for CPU tensors, small inputs, or unavailable Triton/GPU runtimes.

Install a compatible PyTorch and Triton environment for your platform, then call `vector_add(x, y)` from Python. GPU execution requires a compatible Linux GPU stack supported by the installed Triton build. The standard CI suite validates argument and launch-configuration checks without requiring a GPU; it does not claim that a GPU kernel has been executed in CI.

## AI developer integration

The repository includes three reusable agent skills under `.agents/skills/`:

- `proisc-compiler-optimization`: performance work and fair benchmark methodology.
- `proisc-gpu-triton`: GPU kernel correctness, dispatch and measurement.
- `proisc-ai-mcp`: safe AI-assisted build, test and benchmark workflows.

A constrained MCP server is provided in `tools/mcp_server/`. Install it with:

```sh
python3 -m pip install -r tools/mcp_server/requirements.txt
```

The root `.mcp.json` registers the server for compatible clients. It exposes compiler status, build, core tests and lexer benchmark tools; it deliberately does not expose arbitrary shell execution.

## Existing language/tooling foundations

- C17: portable lexer and command-line bootstrap.
- Zig: initial IR and x86-64 instruction-byte encoding utilities.
- Ada: identifier validation and initial type-compatibility rules.
- Mojo: optional checked i32 constant-folding prototype.
- x86-64 Assembly: target ABI and instruction smoke-test foundations.

The current x86-64 code-generation primitive emits only a signed 32-bit constant-return function. Pro I Scrypt is not yet a complete source-to-executable compiler.

## Build and test

C and assembly:
    cmake -S . -B build
    cmake --build build
    ctest --test-dir build --output-on-failure

Zig (0.13.0):
    zig test tools/zig/source_span.zig
    zig test tools/zig/ir.zig

Ada (GNAT):
    gnatmake -gnat2022 -Icompiler/ada -o test_identifier_check compiler/ada/test_identifier_check.adb
    ./test_identifier_check
    gnatmake -gnat2022 -Icompiler/ada -o test_type_rules compiler/ada/test_type_rules.adb
    ./test_type_rules

Rust runtime core:
    cargo fmt --manifest-path compiler/rust/Cargo.toml -- --check
    cargo test --manifest-path compiler/rust/Cargo.toml
    cargo clippy --manifest-path compiler/rust/Cargo.toml --all-targets -- -D warnings

Quiet lexer validation (no token-output formatting):\n    build/proisc --check source.proisc\n\nTriton backend validation (CPU-only):
    python -m unittest discover -s tests/gpu -v

Mojo prototype:
    mojo run tools/mojo/constant_fold.mojo

See compiler/README.md for architecture boundaries and integration status.
