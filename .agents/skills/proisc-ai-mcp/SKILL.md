---
name: proisc-ai-mcp
description: Use the Pro I Scrypt MCP server safely for compiler status, builds, tests and benchmark runs.
---

# Pro I Scrypt AI/MCP workflow

The repository MCP server exposes a constrained tool set:

- `compiler_status`: architecture and integration status.
- `build_project`: configure and build the C/Assembly bootstrap.
- `run_core_tests`: run C/Assembly tests and Rust format, test and Clippy checks.
- `benchmark_lexer`: measure the implemented C lexer with a quiet validation path.

Safety and correctness:

- Never ask the MCP server to execute arbitrary shell commands; it intentionally does not expose such a tool.
- Inspect output and exit codes. A successful build is not proof of a complete compiler.
- Benchmark the same program, input and machine when comparing implementations.
- Label C lexer results as lexer-only, not whole-compiler results.
- Distinguish unavailable GPU hardware from a failed GPU kernel test.
- Do not state that Pro I Scrypt beats C or matches Rust memory usage without reproducible comparative evidence.
