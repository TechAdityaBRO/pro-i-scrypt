# Vendored compiler references

This directory contains small, unmodified starting snapshots from two permissively licensed compiler projects. These files are reference/vendor inputs, not yet part of the Pro I Scrypt build.

## Blood
- File: blood/nodes.blood
- Upstream: https://github.com/anomalyco/blood
- Upstream path: compiler/syntax/nodes.blood
- License: MIT; see blood/LICENSE.
- Intended Pro I Scrypt responsibility: 30% architecture target for the language front end, semantic analysis and compiler transformations.
- Current status: one small reference snapshot only; no complete Blood front end is integrated.

## Rattle
- File: rattle/span.rt
- Upstream: https://github.com/anthropics/rattle
- Upstream path: rattle/compiler/base/src/span.rt
- License: Apache-2.0; see rattle/LICENSE.
- Notices: see rattle/NOTICE and rattle/RATTLE-NOTICE.
- Intended Pro I Scrypt responsibility: 30% architecture target for typed IR, contracts, invariants and validation.
- Current status: one small reference snapshot only; no complete Rattle IR/proof pipeline is integrated.

## Rust core target

The Rust crate is intended to own 40% of the architecture: runtime orchestration, shared interfaces, diagnostics and backend selection. It must not replace Blood's front end or Rattle's typed-IR/contract responsibilities.

## Integration status

These snapshots remain in their original languages (Blood and Rattle), not C, Zig, or Ada modules. They are intentionally not compiled by current CI. Rattle's source depends on its AnTT contracts/specification environment. The current native Pro I Scrypt modules are original implementations and do not require either upstream toolchain.

When modifying a vendored file, retain upstream copyright/license notices and add a clear modification notice. Prefer direct language-layer integration over translating large portions of Blood or Rattle into Rust.
