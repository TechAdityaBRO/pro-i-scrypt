#!/usr/bin/env python3
"""Reproducible smoke benchmark for the current Pro I Scrypt CLI lexer.

This measures only the implemented C CLI tokenizer in quiet validation mode. It is not a Rust/Blood
comparison and must not be presented as a whole-compiler benchmark.
"""
from __future__ import annotations

import argparse
import json
import subprocess
import tempfile
import time
from pathlib import Path


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--executable", required=True)
    parser.add_argument("--repeat", type=int, default=50_000)
    args = parser.parse_args()
    if args.repeat <= 0:
        parser.error("--repeat must be positive")

    executable = Path(args.executable).resolve()
    if not executable.is_file():
        parser.error(f"compiler executable not found: {executable}")

    source_line = b"let value = 42;\n"
    with tempfile.TemporaryDirectory(prefix="proisc-bench-") as temp_dir:
        source = Path(temp_dir) / "input.proisc"
        source.write_bytes(source_line * args.repeat)
        input_bytes = source.stat().st_size
        started = time.perf_counter()
        subprocess.run(
            [str(executable), "--check", str(source)],
            stdout=subprocess.DEVNULL,
            stderr=subprocess.PIPE,
            check=True,
        )
        elapsed = time.perf_counter() - started

    result = {
        "benchmark": "current-c-cli-lexer-smoke",
        "input_bytes": input_bytes,
        "repeat_lines": args.repeat,
        "wall_seconds": round(elapsed, 6),
        "mib_per_second": round(input_bytes / (1024 * 1024) / elapsed, 3),
        "scope_note": "C lexer CLI only; not a Rust/Blood whole-compiler comparison",
    }
    print(json.dumps(result, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
