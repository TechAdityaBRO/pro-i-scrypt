---
name: proisc-compiler-optimization
description: Optimize Pro I Scrypt compiler/runtime hot paths while preserving correctness and measuring build time, throughput, memory and binary size.
---

# Pro I Scrypt compiler optimization

- Read the implementation and tests before editing.
- Keep the architecture target: Rust core 40%, Blood 30%, Rattle 30%. Do not move Blood or Rattle responsibilities into Rust.
- Establish a reproducible baseline before changing hot paths.
- Optimize algorithmic complexity, allocation count, data locality and avoidable copies before micro-optimizing.
- Keep CPU fallback and optional Triton GPU execution.
- Do not claim faster-than-C or Rust-equivalent memory usage without same-machine, same-input, repeated comparisons.
- Report compiler flags, hardware, input size, median and spread.
- Run correctness tests after every optimization; reject speedups that change semantics.
