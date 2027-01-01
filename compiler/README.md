# Compiler and runtime architecture

Pro I Scrypt's target core is divided into three cooperating layers. These are architecture ownership targets, not measured source-code percentages:

| Core layer | Target share | Responsibility | Current status |
| --- | ---: | --- | --- |
| Rust core | 40% | Runtime orchestration, shared interfaces, diagnostics and backend policy | Initial tested runtime crate |
| Blood | 30% | Front end, semantic analysis and compiler transformations | Small licensed reference snapshot only |
| Rattle | 30% | Typed IR, contracts, invariants and validation | Small licensed reference snapshot only |

C17, Zig, Ada and x86-64 Assembly remain supporting/bootstrap and target-specific components. Mojo remains an optional numeric prototype. They do not change the 40/30/30 ownership target.

## Runtime core and backend selection

The Rust crate is named `proisc-core`. It is not intended to become a Rust-written replacement for Blood or Rattle. It owns backend-neutral runtime policy and shared support types.

Its compute selector chooses CPU for empty or small workloads and chooses the Triton GPU path only when both Triton and a compatible GPU are reported available and the workload meets the configured threshold. This is a conservative policy primitive; device discovery and cross-language runtime wiring are future integration work.

## Blood layer

Blood is intended to own the language front end, semantic analysis and compiler transformation passes. The current `vendor/blood/nodes.blood` is a licensed upstream reference snapshot, not a complete Pro I Scrypt front end. It is not compiled by current CI. Integration must preserve the upstream MIT license and keep Blood source in the Blood language.

## Rattle layer

Rattle is intended to own typed intermediate representation, contracts and invariants used to validate transformations. The current `vendor/rattle/span.rt` is a licensed upstream reference snapshot, not a complete Pro I Scrypt IR or proof pipeline. It depends on Rattle's AnTT specification environment and is not compiled by current CI. Integration must preserve Apache-2.0 notices and keep Rattle source in the Rattle language.

## Triton GPU backend

Triton is an external GPU-kernel compiler/runtime, not a fourth language share and not a replacement for the Blood/Rattle compiler layers. The first adapter prototype is `tools/triton/proisc_triton.py`.

The vector-add kernel uses a tiled SPMD launch, masks the final partial tile, and avoids out-of-bounds loads/stores. The wrapper validates equal shapes, same device and dtype, and a power-of-two block size. CPU tensors, small workloads, unsupported dtypes, or missing Triton/GPU support use PyTorch's normal addition fallback.

Install a compatible PyTorch and Triton stack for the target system. GPU execution depends on the installed Triton build and compatible hardware/runtime. The ordinary CI job runs CPU-only validation tests; it does not claim a real GPU execution test. A hardware-enabled runner and numerical/performance tests are required before calling this production-ready.

## Pipeline direction

Pro I Scrypt source -> Blood front end and semantic passes -> Rattle typed IR/contracts -> Rust runtime coordination -> CPU or Triton GPU execution backend -> target-specific code/runtime.

This is the target architecture, not a claim that the complete pipeline is already connected. The existing C lexer, Zig codegen primitive and Ada rules remain separate early foundations until their migration or adapter boundaries are designed and tested.

## Correctness requirements

- Keep CPU execution available when no compatible GPU is present.
- Never dispatch empty or small workloads to the GPU by default.
- Validate tensor shape, dtype, device and launch block size before dispatch.
- Mask tail elements in tiled GPU kernels.
- Keep Blood and Rattle source in their respective languages and preserve licenses.
- Do not claim GPU speedups without benchmarks on named supported hardware.
- Do not claim full language integration until end-to-end compiler tests prove it.
