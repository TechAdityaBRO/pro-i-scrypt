# Pro I Scrypt MCP server

This optional Model Context Protocol server exposes constrained developer tools to compatible AI clients.

## Setup

From the repository root:

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r tools/mcp_server/requirements.txt
```

The root `.mcp.json` registers the server for clients that support this configuration format. Restart/reload the client after installing dependencies.

## Tools

- `compiler_status`: current architecture and integration limits.
- `build_project`: C/Assembly bootstrap Release build.
- `run_core_tests`: C/Assembly and Rust checks.
- `benchmark_lexer`: lexer-only throughput benchmark, 1 to 2,000,000 lines.

The server uses stdio and a fixed command allowlist. It does not expose arbitrary shell execution, file writes, network access or environment inspection. Only run it from a trusted checkout.
