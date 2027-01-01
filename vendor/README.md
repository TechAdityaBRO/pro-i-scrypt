# Vendored compiler references

This directory contains small, unmodified starting snapshots from two permissively licensed compiler projects. These files are reference/vendor inputs, not yet part of the Pro I Scrypt build.

## Blood
- File: blood/nodes.blood
- Upstream: https://github.com/anomalyco/blood
- Upstream path: compiler/syntax/nodes.blood
- License: MIT; see blood/LICENSE.
- Purpose: reference for AST/meta-node naming and compiler front-end architecture.

## Rattle
- File: rattle/span.rt
- Upstream: https://github.com/anthropics/rattle
- Upstream path: rattle/compiler/base/src/span.rt
- License: Apache-2.0; see rattle/LICENSE.
- Notices: see rattle/NOTICE and rattle/RATTLE-NOTICE.
- Purpose: reference for explicit source ranges and contract-oriented compiler invariants.

## Integration status

These snapshots remain in their original languages (Blood and Rattle), not C, Zig, or Ada modules. They are intentionally not compiled by current CI. Rattle's source depends on its AnTT contracts/specification environment. The current native Pro I Scrypt modules are original implementations and do not require either upstream toolchain.

When modifying a vendored file, retain upstream copyright/license notices and add a clear modification notice. Prefer porting behavior into native Pro I Scrypt modules when direct integration would pull in a large unrelated runtime or proof system.
