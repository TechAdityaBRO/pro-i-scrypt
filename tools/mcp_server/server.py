"""Read-only/safe-command MCP tools for Pro I Scrypt developer workflows.

The server exposes a small allowlist of project actions. It never accepts
arbitrary shell commands, scripts, paths, or environment-variable overrides.
"""
from __future__ import annotations

import json
import subprocess
import tempfile
from pathlib import Path

from mcp.server.fastmcp import FastMCP

ROOT = Path(__file__).resolve().parents[2]
mcp = FastMCP("pro-i-scrypt")


def _run(args: list[str], *, timeout: int = 300) -> dict[str, object]:
    completed = subprocess.run(
        args,
        cwd=ROOT,
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        timeout=timeout,
        check=False,
    )
    return {
        "command": args,
        "exit_code": completed.returncode,
        "output": completed.stdout[-20000:],
    }


@mcp.tool()
def compiler_status() -> str:
    """Describe implemented compiler components and honest integration limits."""
    return json.dumps({
        "project": "Pro I Scrypt",
        "architecture_targets": {
            "rust_core": "40% — orchestration, diagnostics and backend policy",
            "blood": "30% — front end and semantic passes",
            "rattle": "30% — typed IR, contracts and invariants",
        },
        "gpu_backend": "Triton prototype; real GPU execution requires compatible hardware",
        "status": "early-stage; Blood and Rattle are licensed reference snapshots, not fully integrated",
        "performance_claims": "No verified claim of beating C or matching Rust memory usage",
    }, indent=2)


@mcp.tool()
def build_project() -> str:
    """Configure and build the C/Assembly bootstrap in Release mode."""
    return json.dumps(_run([
        "cmake", "-S", ".", "-B", "build-mcp", "-DCMAKE_BUILD_TYPE=Release"
    ]) | {"configure": True}, indent=2) + "\n" + json.dumps(
        _run(["cmake", "--build", "build-mcp", "--parallel"]), indent=2
    )


@mcp.tool()
def run_core_tests() -> str:
    """Run C/Assembly tests and Rust core formatting, tests and Clippy."""
    results = [
        _run(["ctest", "--test-dir", "build-mcp", "--output-on-failure"]),
        _run(["cargo", "fmt", "--manifest-path", "compiler/rust/Cargo.toml", "--", "--check"]),
        _run(["cargo", "test", "--manifest-path", "compiler/rust/Cargo.toml"]),
        _run(["cargo", "clippy", "--manifest-path", "compiler/rust/Cargo.toml", "--all-targets", "--", "-D", "warnings"]),
    ]
    return json.dumps(results, indent=2)


@mcp.tool()
def benchmark_lexer(lines: int = 50000) -> str:
    """Measure the current C lexer using quiet validation; lines must be 1..2,000,000."""
    if not 1 <= lines <= 2_000_000:
        raise ValueError("lines must be between 1 and 2,000,000")
    executable = ROOT / "build-mcp" / "proisc"
    if not executable.is_file():
        raise RuntimeError("build_project must succeed before benchmark_lexer")
    with tempfile.TemporaryDirectory(prefix="proisc-mcp-bench-") as directory:
        source = Path(directory) / "input.proisc"
        source.write_bytes(b"let value = 42;\n" * lines)
        return json.dumps(_run([
            "python3", "benchmarks/measure_cli.py",
            "--executable", str(executable), "--repeat", str(lines),
        ]), indent=2)


if __name__ == "__main__":
    mcp.run(transport="stdio")
