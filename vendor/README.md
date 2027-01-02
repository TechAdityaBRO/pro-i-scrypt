# Blood compiler references and upstream source

The existing `vendor/blood/` directory contains a small, licensed reference snapshot only. The complete Blood repository is much larger, so this PR adds a reproducible pinned-source import rather than pretending that the small snapshot is the full compiler.

## Full upstream source

- Repository: https://github.com/anomalyco/blood
- Branch observed at import: `dev`
- Pinned commit: `d59c051bc1af1203b892968a2342cf1a25c38ca1`
- License: MIT; retain the upstream `LICENSE` and copyright notices.
- Import command: `tools/blood/fetch_upstream.sh`
- Default local destination: `vendor/blood-upstream/` (ignored by Git so upstream files are not accidentally mixed into Pro I Scrypt commits).
- CI workflow: **Blood upstream import**; it packages the exact source revision as a downloadable workflow artifact.

## Why pin instead of tracking dev?

A moving branch makes compiler behavior and benchmarks irreproducible. The import script checks out one exact commit. Updating the pin must be a deliberate reviewed change.

## Security, speed and accuracy plan

The imported upstream tree is kept unchanged. Hardening and optimisation must be added as separate, reviewable patches so upstream behavior remains easy to compare.

1. Establish a buildable baseline from this exact source revision.
2. Run upstream parser, type-checker, ownership, compiler and runtime tests before changing behavior.
3. Add fuzz/property and regression tests around parsing, name resolution, type checking, ownership and code generation.
4. Audit unsafe/native boundaries, bounds handling, filesystem/process access and dependency/toolchain inputs.
5. Profile representative workloads first; optimise measured hot paths only.
6. Compare output and diagnostics against unmodified upstream for accuracy; compare performance on identical workloads and hardware.

**Current status:** this PR provides reproducible access to the complete upstream source. It does not yet claim that Pro I Scrypt builds Blood, has hardened it, or is faster than C/Rust. Those claims require passing tests and measured results.
