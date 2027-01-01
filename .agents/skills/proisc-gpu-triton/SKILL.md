---
name: proisc-gpu-triton
description: Develop and validate Pro I Scrypt GPU kernels using Triton with safe CPU fallback.
---

# Pro I Scrypt Triton GPU development

- Use Triton for tiled GPU kernels; do not replace the Blood or Rattle compiler layers with Triton.
- Validate shape, dtype, device, strides and launch parameters before dispatch.
- Mask tail lanes and test non-multiple tile sizes.
- Keep CPU execution available when no compatible GPU is present.
- Benchmark end-to-end time including dispatch and transfers, not only kernel time.
- Use hardware-backed CI for GPU correctness and performance. CPU-only CI must clearly report GPU tests as skipped.
- Never infer GPU speedup from CPU-only validation.
