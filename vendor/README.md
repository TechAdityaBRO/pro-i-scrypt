# Vendored compiler references

This directory contains a deliberately small, unmodified starting snapshot from two permissively licensed compiler projects. These files are **reference/vendor inputs**, not yet part of the Pro I Scrypt build.

## Blood

- File: `blood/nodes.blood`
- Upstream: https://github.com/anomalyco/blood
- Upstream path: `compiler/syntax/nodes.blood`
- License: MIT; see `blood/LICENSE`.
- Purpose: a compact example of centralized AST/meta-node naming and canonical field mapping.

## Rattle

- File: `rattle/span.rt`
- Upstream: https://github.com/anthropics/rattle
- Upstream path: `rattle/compiler/base/src/span.rt`
- License: Apache-2.0; see `rattle/LICENSE`.
- Notices: see `rattle/NOTICE` and `rattle/RATTLE-NOTICE`.
- Purpose: a compact source-span value type with explicit range semantics.

## Integration status

These are snapshots in their original languages (Blood and Rattle), not C, Zig, Ada, or Rust modules. They are intentionally not compiled by the current CMake/CTest, Zig, or GNAT jobs. Their APIs depend on their respective language toolchains and, in Rattle's case, its AnTT contracts/specification environment. Do not treat them as functioning Pro I Scrypt compiler components until they are ported or the relevant toolchains are added and tests pass.

When modifying a vendored file, retain upstream copyright/license notices and add a clear modification notice in that file. Prefer porting behavior into native Pro I Scrypt modules when direct integration would pull in a large unrelated runtime or proof system.
